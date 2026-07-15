#include "MovableBakedGIDxrBake.h"

#include "HAL/IConsoleManager.h"
#include "Misc/EngineVersion.h"

#if RHI_RAYTRACING
#include "Async/ParallelFor.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/LightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Containers/DynamicRHIResourceArray.h"
#include "DataDrivenShaderPlatformInfo.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GlobalRenderResources.h"
#include "GlobalShader.h"
#include "MBGIStaticDDGIAsset.h"
#include "Materials/MaterialInterface.h"
#include "RHIStaticStates.h"
#include "Math/DoubleFloat.h"
#include "Math/Float16Color.h"
#include "PipelineStateCache.h"
#include "RayTracingInstanceBufferUtil.h"
#include "RayTracingPayloadType.h"
#include "RenderingThread.h"
#include "RenderUtils.h"
#include "RHI.h"
#include "RHICommandList.h"
#include "RHIResources.h"
#include "RHIUtilities.h"
#include "ShaderParameters.h"
#include "ShaderParameterStruct.h"
#include "StaticMeshResources.h"
#include "UniformBuffer.h"
#endif

DEFINE_LOG_CATEGORY_STATIC(LogMovableBakedGIDxrBake, Log, All);

void FMovableBakedGIDxrBake::Initialize()
{
    UE_LOG(LogMovableBakedGIDxrBake, Log, TEXT("Static DDGI Editor DXR bake module initialized (Phase 3, public-RHI baker-owned acceleration structures)."));
}

void FMovableBakedGIDxrBake::Shutdown()
{
}

#if RHI_RAYTRACING

// Per-instance geometry bound to each hit-group record as a local uniform buffer. The closest-hit shader
// references it by name in the .usf, which is what makes it auto-bind (no FParameters needed on the CHS).
// Increment 3b carries the packed-tangents SRV (for smooth normals); 3c will add UVs + a base-color texture.
BEGIN_UNIFORM_BUFFER_STRUCT(FMBGIVertexData, )
    SHADER_PARAMETER_SRV(Buffer<float4>, TangentsSRV) // SNORM packed tangents; element [2v+1].xyz = vertex normal
    SHADER_PARAMETER(FVector3f, ConstAlbedo)          // per-instance average base colour (linear)
    SHADER_PARAMETER(FVector3f, ConstEmissive)        // per-instance average emissive (linear, HDR)
END_UNIFORM_BUFFER_STRUCT()
IMPLEMENT_UNIFORM_BUFFER_STRUCT(FMBGIVertexData, "MBGIVertexData");

// Probe ray-generation shader: traces MBGI_RaysPerProbe directions per probe against the TLAS and
// writes each ray's hit distance (or -1 for a miss) to a flat output buffer.
class FMBGIProbeTraceRGS : public FGlobalShader
{
    DECLARE_GLOBAL_SHADER(FMBGIProbeTraceRGS);
    SHADER_USE_ROOT_PARAMETER_STRUCT(FMBGIProbeTraceRGS, FGlobalShader)

    BEGIN_SHADER_PARAMETER_STRUCT(FParameters, )
        SHADER_PARAMETER_SRV(RaytracingAccelerationStructure, MBGI_TLAS)
        SHADER_PARAMETER_UAV(RWStructuredBuffer<float4>, MBGI_RadianceDistanceOutput)
        SHADER_PARAMETER(FIntVector, MBGI_ProbeCounts)
        SHADER_PARAMETER(int32, MBGI_RaysPerProbe)
        SHADER_PARAMETER(float, MBGI_MaxTraceDistance)
        SHADER_PARAMETER(FVector4f, MBGI_VolumeExtent)
        SHADER_PARAMETER(FMatrix44f, MBGI_VolumeToWorld)
        SHADER_PARAMETER(FVector3f, MBGI_SunDirection)
        SHADER_PARAMETER(FVector3f, MBGI_SunColor)
        SHADER_PARAMETER(FVector3f, MBGI_SkyColor)
        SHADER_PARAMETER(FVector3f, MBGI_GroundColor)
        SHADER_PARAMETER(FVector3f, MBGI_ConstAlbedo)
        SHADER_PARAMETER(float, MBGI_EnvironmentIntensity)
        SHADER_PARAMETER(float, MBGI_DirectLightScale)
        SHADER_PARAMETER(float, MBGI_SunSoftness)
        SHADER_PARAMETER(float, MBGI_AoDistance)
        SHADER_PARAMETER(float, MBGI_AoStrength)
        SHADER_PARAMETER_TEXTURE(Texture2D, MBGI_PrevIrradiance)
        SHADER_PARAMETER_SAMPLER(SamplerState, MBGI_PrevIrradianceSampler)
        SHADER_PARAMETER(FVector4f, MBGI_PrevIrradianceAtlasInfo)
        SHADER_PARAMETER(int32, MBGI_HasPrevIrradiance)
        SHADER_PARAMETER(FVector4f, MBGI_WorldToVolumeRow0)
        SHADER_PARAMETER(FVector4f, MBGI_WorldToVolumeRow1)
        SHADER_PARAMETER(FVector4f, MBGI_WorldToVolumeRow2)
        SHADER_PARAMETER_TEXTURE(Texture2D, MBGI_SkyEnvironmentTexture)  // equirect sky radiance (from SkyMaterial)
        SHADER_PARAMETER_SAMPLER(SamplerState, MBGI_SkyEnvironmentSampler)
        SHADER_PARAMETER(int32, MBGI_HasSkyEnvironment)                  // 1 = sample sky on ray miss, 0 = miss returns black
        SHADER_PARAMETER_SRV(StructuredBuffer<float4>, MBGI_ProbeOffsets) // per-probe relocation (xyz cm, w active)
        SHADER_PARAMETER(int32, MBGI_HasProbeOffsets)                    // 1 = trace from grid + offset
    END_SHADER_PARAMETER_STRUCT()

    static bool ShouldCompilePermutation(const FGlobalShaderPermutationParameters& Parameters)
    {
        return ShouldCompileRayTracingShadersForProject(Parameters.Platform);
    }

    static ERayTracingPayloadType GetRayTracingPayloadType(const int32 PermutationId)
    {
        return ERayTracingPayloadType::Default;
    }
};
IMPLEMENT_GLOBAL_SHADER(FMBGIProbeTraceRGS, "/Plugin/MovableBakedGI/MovableBakedGIProbeTrace.usf", "MBGIProbeTraceRGS", SF_RayGen);

// Minimal closest-hit: record the hit distance in the payload.
class FMBGIProbeTraceCHS : public FGlobalShader
{
    DECLARE_GLOBAL_SHADER(FMBGIProbeTraceCHS);
public:
    FMBGIProbeTraceCHS() = default;
    FMBGIProbeTraceCHS(const ShaderMetaType::CompiledShaderInitializerType& Initializer) : FGlobalShader(Initializer) {}

    static bool ShouldCompilePermutation(const FGlobalShaderPermutationParameters& Parameters)
    {
        return ShouldCompileRayTracingShadersForProject(Parameters.Platform);
    }

    static ERayTracingPayloadType GetRayTracingPayloadType(const int32 PermutationId)
    {
        return ERayTracingPayloadType::Default;
    }
};
// Closest-hit lives in its own .usf so its reference to the FMBGIVertexData uniform buffer does not attach
// that UB to the ray-gen/miss shaders (which would then fault as an unbound uniform buffer at dispatch).
IMPLEMENT_GLOBAL_SHADER(FMBGIProbeTraceCHS, "/Plugin/MovableBakedGI/MovableBakedGIProbeTraceCHS.usf", "MBGIProbeTraceCHS", SF_RayHitGroup);

// Minimal miss: mark the payload as a miss.
class FMBGIProbeTraceMS : public FGlobalShader
{
    DECLARE_GLOBAL_SHADER(FMBGIProbeTraceMS);
public:
    FMBGIProbeTraceMS() = default;
    FMBGIProbeTraceMS(const ShaderMetaType::CompiledShaderInitializerType& Initializer) : FGlobalShader(Initializer) {}

    static bool ShouldCompilePermutation(const FGlobalShaderPermutationParameters& Parameters)
    {
        return ShouldCompileRayTracingShadersForProject(Parameters.Platform);
    }

    static ERayTracingPayloadType GetRayTracingPayloadType(const int32 PermutationId)
    {
        return ERayTracingPayloadType::Default;
    }
};
IMPLEMENT_GLOBAL_SHADER(FMBGIProbeTraceMS, "/Plugin/MovableBakedGI/MovableBakedGIProbeTrace.usf", "MBGIProbeTraceMS", SF_RayMiss);

namespace MBGIDxrBake
{
    // One static-mesh instance to trace against: its engine-built BLAS plus a world transform.
    struct FGatheredInstance
    {
        FRayTracingGeometry* Geometry = nullptr;
        FMatrix Transform = FMatrix::Identity;
        int32 NumTriangles = 0;
        FRHIShaderResourceView* TangentSRV = nullptr; // packed-tangents SRV for smooth normals (may be null)
        FVector3f Albedo = FVector3f(0.8f, 0.8f, 0.8f);   // per-instance average base colour (material[0])
        FVector3f Emissive = FVector3f(0.0f, 0.0f, 0.0f); // per-instance average emissive
    };

    // Gathers visible static-mesh geometry from the world on the game thread. Skeletal meshes are
    // never gathered (they are lit at runtime but excluded from the bake by design).
    static void GatherStaticMeshInstances_GameThread(const FMBGIDDGIDxrBakeInput& Input, TArray<FGatheredInstance>& Out)
    {
        for (TActorIterator<AActor> ActorIt(Input.World); ActorIt; ++ActorIt)
        {
            AActor* Actor = *ActorIt;
            if (!Actor)
            {
                continue;
            }

            TArray<UStaticMeshComponent*> Components;
            Actor->GetComponents<UStaticMeshComponent>(Components);
            for (UStaticMeshComponent* Component : Components)
            {
                if (!Component || !Component->IsVisible())
                {
                    continue;
                }

                UStaticMesh* StaticMesh = Component->GetStaticMesh();
                if (!StaticMesh)
                {
                    continue;
                }

                FStaticMeshRenderData* RenderData = StaticMesh->GetRenderData();
                if (!RenderData || RenderData->LODResources.Num() == 0)
                {
                    continue;
                }

                FStaticMeshLODResources& LOD = RenderData->LODResources[0];

                FGatheredInstance Instance;
                Instance.Geometry = &LOD.RayTracingGeometry;
                Instance.Transform = Component->GetComponentTransform().ToMatrixWithScale();
                Instance.NumTriangles = LOD.GetNumTriangles();
                Instance.TangentSRV = LOD.VertexBuffers.StaticMeshVertexBuffer.GetTangentsSRV();

                // Per-instance average material colour (material slot 0), looked up in the editor-flattened maps.
                const UMaterialInterface* Material = Component->GetMaterial(0);
                const FVector3f* AlbedoPtr = Material ? Input.MaterialAlbedo.Find(Material) : nullptr;
                const FVector3f* EmissivePtr = Material ? Input.MaterialEmissive.Find(Material) : nullptr;
                Instance.Albedo = AlbedoPtr ? *AlbedoPtr : Input.FallbackAlbedo;
                Instance.Emissive = EmissivePtr ? *EmissivePtr : FVector3f(0.0f, 0.0f, 0.0f);

                Out.Add(Instance);
            }
        }
    }

    // Gathers the scene's first visible directional light directly (self-contained; the DXR path does NOT
    // use the deprecated CPU light collector). Returns false when the world has no directional light.
    static bool GatherDirectionalLight_GameThread(const UWorld* World, FVector3f& OutDirectionToLight, FVector3f& OutColor)
    {
        if (!World)
        {
            return false;
        }

        for (TActorIterator<AActor> ActorIt(World); ActorIt; ++ActorIt)
        {
            AActor* Actor = *ActorIt;
            if (!Actor)
            {
                continue;
            }

            TArray<UDirectionalLightComponent*> Components;
            Actor->GetComponents<UDirectionalLightComponent>(Components);
            for (const UDirectionalLightComponent* Light : Components)
            {
                if (!Light || !Light->IsVisible())
                {
                    continue;
                }

                // Direction toward the light is opposite the light component's forward (+X) axis.
                const FVector DirToLight = (-Light->GetComponentTransform().GetUnitAxis(EAxis::X)).GetSafeNormal(SMALL_NUMBER, FVector::UpVector);
                OutDirectionToLight = FVector3f((float)DirToLight.X, (float)DirToLight.Y, (float)DirToLight.Z);

                const FLinearColor LightColor = Light->GetLightColor();
                OutColor = FVector3f(LightColor.R, LightColor.G, LightColor.B) * FMath::Max(0.0f, Light->Intensity);
                return true;
            }
        }
        return false;
    }

    // Builds a baker-owned TLAS from the gathered instances' engine BLAS on the render thread.
    // Follows the public-RHI sequence proven by Engine RayTracingTestbed.cpp. Returns the built
    // scene + its shader-readable SRV via the out-params. (Increment 2 will keep the AS result/
    // scratch/instance buffers alive across the trace; Increment 1 relies on RHI deferred deletion.)
    static bool BuildTopLevelAccelerationStructure_RenderThread(
        FRHICommandListImmediate& RHICmdList,
        const TArray<FGatheredInstance>& Gathered,
        FRayTracingSceneRHIRef& OutScene,
        FShaderResourceViewRHIRef& OutSceneSRV,
        int32& OutValidInstances,
        int64& OutTotalTriangles,
        TArray<int32>& OutInstanceSegmentCounts,
        TArray<FRHIShaderResourceView*>& OutInstanceTangentSRVs,
        TArray<FVector3f>& OutInstanceAlbedo,
        TArray<FVector3f>& OutInstanceEmissive,
        FString& OutError)
    {
        OutValidInstances = 0;
        OutTotalTriangles = 0;
        OutInstanceSegmentCounts.Reset();
        OutInstanceTangentSRVs.Reset();
        OutInstanceAlbedo.Reset();
        OutInstanceEmissive.Reset();

        // Resolve each instance's BLAS RHI (engine-built for static meshes when ray tracing is on).
        TArray<FRayTracingGeometryInstance> Instances;
        TArray<FMatrix> InstanceTransforms; // stable backing storage for the per-instance Transforms views
        Instances.Reserve(Gathered.Num());
        InstanceTransforms.Reserve(Gathered.Num());

        for (const FGatheredInstance& Gather : Gathered)
        {
            if (!Gather.Geometry || !Gather.Geometry->IsValid())
            {
                continue;
            }

            FRHIRayTracingGeometry* BLAS = Gather.Geometry->RayTracingGeometryRHI.GetReference();
            if (!BLAS)
            {
                continue;
            }

            const int32 TransformIndex = InstanceTransforms.Add(Gather.Transform);

            FRayTracingGeometryInstance Instance;
            Instance.GeometryRHI = BLAS;
            Instance.NumTransforms = 1;
            Instance.Transforms = MakeArrayView(&InstanceTransforms[TransformIndex], 1);
            Instance.Mask = 0xFF;
            Instances.Add(Instance);

            // One hit-group record is bound per (instance, segment); segments = mesh sections on the BLAS.
            const int32 NumSegments = FMath::Max(1, (int32)BLAS->GetNumSegments());
            OutInstanceSegmentCounts.Add(NumSegments);
            OutInstanceTangentSRVs.Add(Gather.TangentSRV);
            OutInstanceAlbedo.Add(Gather.Albedo);
            OutInstanceEmissive.Add(Gather.Emissive);

            ++OutValidInstances;
            OutTotalTriangles += Gather.NumTriangles;
        }

        if (Instances.Num() == 0)
        {
            OutError = TEXT("no static-mesh BLAS were resident (enable Hardware Ray Tracing and ensure meshes are loaded)");
            return false;
        }

        // Create the RHI scene + prefix-sum bookkeeping (1 layer, 1 shader slot/segment, 1 miss slot).
        FRayTracingSceneWithGeometryInstances SceneWithInstances = CreateRayTracingSceneWithGeometryInstances(
            Instances,
            /*NumLayers*/ 1,
            /*NumShaderSlotsPerGeometrySegment*/ 1,
            /*NumMissShaderSlots*/ 1);

        OutScene = SceneWithInstances.Scene;
        if (!OutScene.IsValid())
        {
            OutError = TEXT("CreateRayTracingSceneWithGeometryInstances returned an invalid scene");
            return false;
        }

        const FRayTracingSceneInitializer2& SceneInitializer = OutScene->GetInitializer();

        const ERayTracingAccelerationStructureFlags SceneBuildFlags = ERayTracingAccelerationStructureFlags::FastTrace;
        const FRayTracingAccelerationStructureSize SceneSize = RHICalcRayTracingSceneSize(Instances.Num(), SceneBuildFlags);

        // AS result buffer (app-owned) + scratch buffer.
        FRHIResourceCreateInfo SceneBufferInfo(TEXT("MBGI_DxrSceneBuffer"));
        FBufferRHIRef SceneBuffer = RHICmdList.CreateBuffer(
            uint32(SceneSize.ResultSize), BUF_AccelerationStructure, 0, ERHIAccess::BVHWrite, SceneBufferInfo);

        FRHIResourceCreateInfo ScratchBufferInfo(TEXT("MBGI_DxrSceneScratch"));
        FBufferRHIRef ScratchBuffer = RHICmdList.CreateBuffer(
            uint32(SceneSize.BuildScratchSize), BUF_UnorderedAccess, GRHIRayTracingScratchBufferAlignment, ERHIAccess::UAVCompute, ScratchBufferInfo);

        // Native instance descriptor buffer (compute-built) + acceleration-structure address buffer.
        FRWBufferStructured InstanceBuffer;
        InstanceBuffer.Initialize(RHICmdList, TEXT("MBGI_DxrInstanceBuffer"), GRHIRayTracingInstanceDescriptorSize, SceneInitializer.NumNativeInstancesPerLayer[0]);

        const uint32 NumReferencedGeometries = SceneInitializer.ReferencedGeometries.Num();
        FByteAddressBuffer AccelerationStructureAddressesBuffer;
        AccelerationStructureAddressesBuffer.Initialize(RHICmdList, TEXT("MBGI_DxrASAddresses"), NumReferencedGeometries * sizeof(FRayTracingAccelerationStructureAddress), BUF_Volatile);

        // Upload buffers consumed by BuildRayTracingInstanceBuffer.
        const uint32 InstanceUploadBytes = SceneInitializer.NumNativeInstancesPerLayer[0] * sizeof(FRayTracingInstanceDescriptorInput);
        FRHIResourceCreateInfo InstanceUploadInfo(TEXT("MBGI_DxrInstanceUpload"));
        FBufferRHIRef InstanceUploadBuffer = RHICmdList.CreateStructuredBuffer(
            sizeof(FRayTracingInstanceDescriptorInput), InstanceUploadBytes, BUF_ShaderResource | BUF_Volatile, InstanceUploadInfo);
        FShaderResourceViewRHIRef InstanceUploadSRV = RHICmdList.CreateShaderResourceView(InstanceUploadBuffer);

        const uint32 TransformUploadBytes = SceneWithInstances.NumNativeCPUInstances * 3 * sizeof(FVector4f);
        FRHIResourceCreateInfo TransformUploadInfo(TEXT("MBGI_DxrTransformUpload"));
        FBufferRHIRef TransformUploadBuffer = RHICmdList.CreateStructuredBuffer(
            sizeof(FVector4f), FMath::Max<uint32>(TransformUploadBytes, sizeof(FVector4f)), BUF_ShaderResource | BUF_Volatile, TransformUploadInfo);
        FShaderResourceViewRHIRef TransformUploadSRV = RHICmdList.CreateShaderResourceView(TransformUploadBuffer);

        {
            FRayTracingInstanceDescriptorInput* InstanceUploadData = (FRayTracingInstanceDescriptorInput*)RHICmdList.LockBuffer(InstanceUploadBuffer, 0, InstanceUploadBytes, RLM_WriteOnly);
            FVector4f* TransformUploadData = (FVector4f*)RHICmdList.LockBuffer(TransformUploadBuffer, 0, FMath::Max<uint32>(TransformUploadBytes, sizeof(FVector4f)), RLM_WriteOnly);

            FillRayTracingInstanceUploadBuffer(
                OutScene,
                FVector::ZeroVector,
                Instances,
                SceneWithInstances.InstanceGeometryIndices,
                SceneWithInstances.BaseUploadBufferOffsets,
                SceneWithInstances.NumNativeGPUSceneInstances,
                SceneWithInstances.NumNativeCPUInstances,
                MakeArrayView(InstanceUploadData, SceneInitializer.NumNativeInstancesPerLayer[0]),
                MakeArrayView(TransformUploadData, SceneWithInstances.NumNativeCPUInstances * 3));

            RHICmdList.UnlockBuffer(TransformUploadBuffer);
            RHICmdList.UnlockBuffer(InstanceUploadBuffer);
        }

        // Acceleration-structure GPU addresses can only be read on the RHI timeline (compaction /
        // defragmentation may move them), so defer the fill via EnqueueLambda. Capture the buffer and
        // the geometry refs by value so they outlive this function's scope; the lambda runs (in command
        // order) before BuildRayTracingInstanceBuffer consumes the addresses.
        {
            FBufferRHIRef AddressesBufferRHI = AccelerationStructureAddressesBuffer.Buffer;
            TArray<FRayTracingGeometryRHIRef> ReferencedGeometries = SceneInitializer.ReferencedGeometries;
            RHICmdList.EnqueueLambda(
                [AddressesBufferRHI, ReferencedGeometries](FRHICommandListImmediate& RHICmdListLambda)
                {
                    const uint32 NumGeom = ReferencedGeometries.Num();
                    FRayTracingAccelerationStructureAddress* Addresses = (FRayTracingAccelerationStructureAddress*)RHICmdListLambda.LockBuffer(
                        AddressesBufferRHI, 0, NumGeom * sizeof(FRayTracingAccelerationStructureAddress), RLM_WriteOnly);
                    for (uint32 GeometryIndex = 0; GeometryIndex < NumGeom; ++GeometryIndex)
                    {
                        Addresses[GeometryIndex] = ReferencedGeometries[GeometryIndex]->GetAccelerationStructureAddress(RHICmdListLambda.GetGPUMask().ToIndex());
                    }
                    RHICmdListLambda.UnlockBuffer(AddressesBufferRHI);
                });
        }

        BuildRayTracingInstanceBuffer(
            RHICmdList,
            /*GPUScene*/ nullptr,
            FDFVector3{},
            InstanceBuffer.UAV,
            InstanceUploadSRV,
            AccelerationStructureAddressesBuffer.SRV,
            TransformUploadSRV,
            SceneWithInstances.NumNativeGPUSceneInstances,
            SceneWithInstances.NumNativeCPUInstances,
            {},
            /*CullingParameters*/ nullptr,
            /*DebugInstanceGPUSceneIndexUAV*/ nullptr);

        RHICmdList.BindAccelerationStructureMemory(OutScene, SceneBuffer, 0);

        FRayTracingSceneBuildParams BuildParams;
        BuildParams.Scene = OutScene;
        BuildParams.ScratchBuffer = ScratchBuffer;
        BuildParams.ScratchBufferOffset = 0;
        BuildParams.InstanceBuffer = InstanceBuffer.Buffer;
        BuildParams.InstanceBufferOffset = 0;
        RHICmdList.BuildAccelerationStructure(BuildParams);

        RHICmdList.Transition(FRHITransitionInfo(OutScene.GetReference(), ERHIAccess::BVHWrite, ERHIAccess::BVHRead));

        FShaderResourceViewInitializer SceneViewInitializer(SceneBuffer, OutScene->GetLayerBufferOffset(0), 0);
        OutSceneSRV = RHICmdList.CreateShaderResourceView(SceneViewInitializer);

        return true;
    }

    struct FProbeTraceStats
    {
        int64 HitCount = 0;
        int64 MissCount = 0;
        double MeanHitDistanceCm = 0.0;
        float MinHitDistanceCm = 0.0f;
        float MaxHitDistanceCm = 0.0f;
    };

    // Analytic single-bounce lighting inputs for the ray-gen shader (Increment 3a: constant albedo,
    // unshadowed sun + hemisphere ambient). Real per-instance materials arrive in 3b/3c.
    struct FMBGIBakeShadingParams
    {
        FVector3f SunDirection = FVector3f(0.0f, 0.0f, 1.0f);
        FVector3f SunColor = FVector3f(0.0f, 0.0f, 0.0f);
        FVector3f SkyColor = FVector3f(0.0f, 0.0f, 0.0f);
        FVector3f GroundColor = FVector3f(0.0f, 0.0f, 0.0f);
        FVector3f ConstAlbedo = FVector3f(0.5f, 0.5f, 0.5f);
        float EnvironmentIntensity = 0.0f;
        float DirectLightScale = 1.0f;
        float SunSoftnessRadians = 0.04f;
        float AoDistanceCm = 1500.0f;
        float AoStrength = 1.0f;
    };

    // Increment 2a: build the ray tracing pipeline, dispatch one ray per (probe, direction) against
    // the TLAS, read back the per-ray hit distances and summarise them. Proves the trace pipeline
    // end to end before the octahedral atlas math (Increment 2b) is added.
    static bool TraceProbes_RenderThread(
        FRHICommandListImmediate& RHICmdList,
        FRHIRayTracingScene* Scene,
        FRHIShaderResourceView* SceneSRV,
        const TArray<int32>& InstanceSegmentCounts,
        const TArray<FRHIShaderResourceView*>& InstanceTangentSRVs,
        const TArray<FVector3f>& InstanceAlbedo,
        const TArray<FVector3f>& InstanceEmissive,
        const FIntVector& ProbeCounts,
        int32 RaysPerProbe,
        const FVector3f& VolumeExtent,
        const FMatrix44f& VolumeToWorld,
        float MaxTraceDistanceCm,
        const FMBGIBakeShadingParams& Shading,
        FRHITexture* PrevIrradianceTexture,
        const FVector4f& PrevIrradianceAtlasInfo,
        bool bHasPrevIrradiance,
        const FVector4f& WorldToVolumeRow0,
        const FVector4f& WorldToVolumeRow1,
        const FVector4f& WorldToVolumeRow2,
        FRHITexture* SkyEnvironmentTexture,
        bool bHasSkyEnvironment,
        FRHIShaderResourceView* ProbeOffsetSRV,
        bool bHasProbeOffsets,
        TArray<FVector4f>& OutRadianceDistance,
        FProbeTraceStats& OutStats,
        FString& OutError)
    {
        const int32 ProbeCount = FMath::Max(1, ProbeCounts.X) * FMath::Max(1, ProbeCounts.Y) * FMath::Max(1, ProbeCounts.Z);
        const int32 NumRays = ProbeCount * RaysPerProbe;
        if (NumRays <= 0)
        {
            OutError = TEXT("probe/ray count resolved to zero");
            return false;
        }

        FGlobalShaderMap* ShaderMap = GetGlobalShaderMap(GMaxRHIFeatureLevel);
        TShaderMapRef<FMBGIProbeTraceRGS> RayGenShader(ShaderMap);
        TShaderMapRef<FMBGIProbeTraceCHS> ClosestHitShader(ShaderMap);
        TShaderMapRef<FMBGIProbeTraceMS> MissShader(ShaderMap);

        FRayTracingPipelineStateInitializer PipelineInitializer;
        PipelineInitializer.MaxPayloadSizeInBytes = 24; // FDefaultPayload
        // Per-instance hit-group records so each ray's closest-hit reads its own BLAS system index/vertex
        // buffers (required for correct per-hit geometry fetch). With indexing off, every ray reads record 0.
        PipelineInitializer.bAllowHitGroupIndexing = true;

        FRHIRayTracingShader* RayGenTable[] = { RayGenShader.GetRayTracingShader() };
        PipelineInitializer.SetRayGenShaderTable(RayGenTable);
        FRHIRayTracingShader* HitGroupTable[] = { ClosestHitShader.GetRayTracingShader() };
        PipelineInitializer.SetHitGroupTable(HitGroupTable);
        FRHIRayTracingShader* MissTable[] = { MissShader.GetRayTracingShader() };
        PipelineInitializer.SetMissShaderTable(MissTable);

        FRayTracingPipelineState* Pipeline = PipelineStateCache::GetAndOrCreateRayTracingPipelineState(RHICmdList, PipelineInitializer);
        if (!Pipeline)
        {
            OutError = TEXT("failed to create the ray tracing pipeline state");
            return false;
        }

        // Bind the closest-hit shader per (instance, segment) with that instance's packed-tangents buffer as
        // a local uniform buffer, so the CHS can build a smooth interpolated normal. The RHI also populates
        // each record with the geometry's own system index/vertex buffers automatically.
        const int32 HitGroupIndex = FindRayTracingHitGroupIndex(Pipeline, ClosestHitShader.GetRayTracingShader(), /*bRequired*/ true);
        const uint32 NumHitGroupUniformBuffers = ClosestHitShader->ParameterMapInfo.UniformBuffers.Num();
        const FShaderUniformBufferParameter& VertexDataParam = ClosestHitShader->GetUniformBufferParameter<FMBGIVertexData>();

        // Keep the per-instance uniform buffers alive until the dispatch + readback below complete.
        TArray<TUniformBufferRef<FMBGIVertexData>> HeldVertexDataUniformBuffers;
        HeldVertexDataUniformBuffers.Reserve(InstanceSegmentCounts.Num());
        int32 NullTangentSrvCount = 0;

        for (int32 InstanceIndex = 0; InstanceIndex < InstanceSegmentCounts.Num(); ++InstanceIndex)
        {
            FMBGIVertexData VertexData;
            VertexData.TangentsSRV = InstanceTangentSRVs.IsValidIndex(InstanceIndex) ? InstanceTangentSRVs[InstanceIndex] : nullptr;
            VertexData.ConstAlbedo = InstanceAlbedo.IsValidIndex(InstanceIndex) ? InstanceAlbedo[InstanceIndex] : FVector3f(0.8f, 0.8f, 0.8f);
            VertexData.ConstEmissive = InstanceEmissive.IsValidIndex(InstanceIndex) ? InstanceEmissive[InstanceIndex] : FVector3f(0.0f, 0.0f, 0.0f);
            NullTangentSrvCount += VertexData.TangentsSRV ? 0 : 1;

            // MultiFrame + held ref guarantees the UB (and its SRV) outlives the GPU work regardless of frame
            // boundaries; validation is skipped so a (rare) missing tangent SRV does not assert.
            TUniformBufferRef<FMBGIVertexData> VertexDataUB = CreateUniformBufferImmediate(
                VertexData, UniformBuffer_MultiFrame, EUniformBufferValidation::None);
            HeldVertexDataUniformBuffers.Add(VertexDataUB);

            FRHIUniformBuffer* UniformBufferArray[4] = {};
            if (VertexDataParam.IsBound() && VertexDataParam.GetBaseIndex() < UE_ARRAY_COUNT(UniformBufferArray))
            {
                UniformBufferArray[VertexDataParam.GetBaseIndex()] = VertexDataUB.GetReference();
            }

            const int32 NumSegments = FMath::Max(1, InstanceSegmentCounts[InstanceIndex]);
            for (int32 SegmentIndex = 0; SegmentIndex < NumSegments; ++SegmentIndex)
            {
                RHICmdList.SetRayTracingHitGroup(
                    Scene, InstanceIndex, SegmentIndex, 0, Pipeline, HitGroupIndex,
                    NumHitGroupUniformBuffers, UniformBufferArray, 0, nullptr, (uint32)InstanceIndex);
            }
        }
        RHICmdList.SetRayTracingMissShader(Scene, 0, Pipeline, 0, 0, nullptr, 0);

        if (NullTangentSrvCount > 0)
        {
            UE_LOG(LogMovableBakedGIDxrBake, Warning,
                TEXT("MBGI DXR 3b: %d/%d instances had no tangent SRV; those fall back to geometric face normals."),
                NullTangentSrvCount, InstanceSegmentCounts.Num());
        }

        FRHIResourceCreateInfo OutputInfo(TEXT("MBGI_DxrRadianceDistance"));
        FBufferRHIRef OutputBuffer = RHICmdList.CreateBuffer(
            sizeof(FVector4f) * NumRays, BUF_Static | BUF_UnorderedAccess | BUF_StructuredBuffer, sizeof(FVector4f), ERHIAccess::UAVMask, OutputInfo);
        FUnorderedAccessViewRHIRef OutputUAV = RHICmdList.CreateUnorderedAccessView(
            OutputBuffer,
            FRHIViewDesc::CreateBufferUAV().SetType(FRHIViewDesc::EBufferType::Structured).SetStride(sizeof(FVector4f)).SetNumElements(NumRays));

        FMBGIProbeTraceRGS::FParameters Parameters;
        Parameters.MBGI_TLAS = SceneSRV;
        Parameters.MBGI_RadianceDistanceOutput = OutputUAV;
        Parameters.MBGI_ProbeCounts = ProbeCounts;
        Parameters.MBGI_RaysPerProbe = RaysPerProbe;
        Parameters.MBGI_MaxTraceDistance = MaxTraceDistanceCm;
        Parameters.MBGI_VolumeExtent = FVector4f(VolumeExtent.X, VolumeExtent.Y, VolumeExtent.Z, 0.0f);
        Parameters.MBGI_VolumeToWorld = VolumeToWorld;
        Parameters.MBGI_SunDirection = Shading.SunDirection;
        Parameters.MBGI_SunColor = Shading.SunColor;
        Parameters.MBGI_SkyColor = Shading.SkyColor;
        Parameters.MBGI_GroundColor = Shading.GroundColor;
        Parameters.MBGI_ConstAlbedo = Shading.ConstAlbedo;
        Parameters.MBGI_EnvironmentIntensity = Shading.EnvironmentIntensity;
        Parameters.MBGI_DirectLightScale = Shading.DirectLightScale;
        Parameters.MBGI_SunSoftness = Shading.SunSoftnessRadians;
        Parameters.MBGI_AoDistance = Shading.AoDistanceCm;
        Parameters.MBGI_AoStrength = Shading.AoStrength;
        Parameters.MBGI_PrevIrradiance = PrevIrradianceTexture ? PrevIrradianceTexture : GBlackTexture->TextureRHI.GetReference();
        Parameters.MBGI_PrevIrradianceSampler = TStaticSamplerState<SF_Bilinear, AM_Clamp, AM_Clamp, AM_Clamp>::GetRHI();
        Parameters.MBGI_PrevIrradianceAtlasInfo = PrevIrradianceAtlasInfo;
        Parameters.MBGI_HasPrevIrradiance = bHasPrevIrradiance ? 1 : 0;
        Parameters.MBGI_WorldToVolumeRow0 = WorldToVolumeRow0;
        Parameters.MBGI_WorldToVolumeRow1 = WorldToVolumeRow1;
        Parameters.MBGI_WorldToVolumeRow2 = WorldToVolumeRow2;
        const bool bBindSky = bHasSkyEnvironment && SkyEnvironmentTexture != nullptr;
        Parameters.MBGI_SkyEnvironmentTexture = bBindSky ? SkyEnvironmentTexture : GBlackTexture->TextureRHI.GetReference();
        Parameters.MBGI_SkyEnvironmentSampler = TStaticSamplerState<SF_Bilinear, AM_Wrap, AM_Clamp, AM_Clamp>::GetRHI();
        Parameters.MBGI_HasSkyEnvironment = bBindSky ? 1 : 0;
        Parameters.MBGI_ProbeOffsets = ProbeOffsetSRV;
        Parameters.MBGI_HasProbeOffsets = (ProbeOffsetSRV != nullptr && bHasProbeOffsets) ? 1 : 0;

        FRayTracingShaderBindingsWriter GlobalBindings;
        SetShaderParameters(GlobalBindings, RayGenShader, Parameters);

        RHICmdList.RayTraceDispatch(Pipeline, RayGenShader.GetRayTracingShader(), Scene, GlobalBindings, RaysPerProbe, ProbeCount);

        // Block until the GPU finishes, then read back the per-ray radiance + hit distance on the CPU.
        GDynamicRHI->RHISubmitCommandsAndFlushGPU();
        GDynamicRHI->RHIBlockUntilGPUIdle();

        const FVector4f* Results = (const FVector4f*)RHICmdList.LockBuffer(OutputBuffer, 0, sizeof(FVector4f) * NumRays, RLM_ReadOnly);
        if (!Results)
        {
            OutError = TEXT("failed to lock the radiance/distance readback buffer");
            return false;
        }

        // Keep the full per-ray radiance (xyz) + hit distance (w, -1 on miss) for the CPU octahedral packing.
        OutRadianceDistance.SetNumUninitialized(NumRays);
        FMemory::Memcpy(OutRadianceDistance.GetData(), Results, sizeof(FVector4f) * NumRays);

        int64 HitCount = 0;
        double SumDistance = 0.0;
        float MinHit = FLT_MAX;
        float MaxHit = 0.0f;
        for (int32 RayIndex = 0; RayIndex < NumRays; ++RayIndex)
        {
            const float Distance = Results[RayIndex].W;
            if (Distance >= 0.0f)
            {
                ++HitCount;
                SumDistance += Distance;
                MinHit = FMath::Min(MinHit, Distance);
                MaxHit = FMath::Max(MaxHit, Distance);
            }
        }
        RHICmdList.UnlockBuffer(OutputBuffer);

        OutStats.HitCount = HitCount;
        OutStats.MissCount = NumRays - HitCount;
        OutStats.MeanHitDistanceCm = HitCount > 0 ? SumDistance / double(HitCount) : 0.0;
        OutStats.MinHitDistanceCm = HitCount > 0 ? MinHit : 0.0f;
        OutStats.MaxHitDistanceCm = MaxHit;
        return true;
    }

    // ------------------------------------------------------------------------------------------
    // CPU octahedral atlas packing (2b distance/sky-vis + 3a bounced RGB).
    //
    // Converts the per-ray radiance + hit distance from the DXR trace into the two RGBA16F octahedral
    // atlases the runtime shader (MovableBakedGIPlugin.usf) samples:
    //   Distance atlas  : R = mean(dist/max), G = mean((dist/max)^2), B = hit ratio, A = 1.
    //   Irradiance atlas: RGB = cosine-weighted bounced irradiance, A = cosine-integrated sky
    //                     visibility (the separable sky term; 1 = fully open to sky, 0 = occluded).
    // The tile origins, 1-texel border copy, octahedral mapping and directional kernels intentionally
    // mirror the editor CPU baker (MovableBakedGIVolumeBaker.cpp) so the packed bytes decode
    // identically at runtime.
    // ------------------------------------------------------------------------------------------

    // Octahedral decode matching MBGI_OctaDecode in both the runtime shader and the editor baker.
    static FVector3f OctaDecodeLocal(float U, float V)
    {
        const float Fx = U * 2.0f - 1.0f;
        const float Fy = V * 2.0f - 1.0f;
        FVector3f N(Fx, Fy, 1.0f - FMath::Abs(Fx) - FMath::Abs(Fy));
        if (N.Z < 0.0f)
        {
            const float X = (1.0f - FMath::Abs(N.Y)) * (N.X >= 0.0f ? 1.0f : -1.0f);
            const float Y = (1.0f - FMath::Abs(N.X)) * (N.Y >= 0.0f ? 1.0f : -1.0f);
            N.X = X;
            N.Y = Y;
        }
        return N.GetSafeNormal(UE_SMALL_NUMBER, FVector3f(0.0f, 0.0f, 1.0f));
    }

    // World-space spherical Fibonacci direction, identical to MBGI_SphericalFibonacci in the ray-gen
    // shader. The rays are volume-independent, so recomputing them on the CPU avoids a direction
    // readback while staying in exact agreement with what was traced.
    static FVector3f SphericalFibonacciDir(int32 SampleIndex, int32 SampleCount)
    {
        const float Phi = FMath::Sqrt(5.0f) * 0.5f + 0.5f;
        const float FractionalPhi = FMath::Frac((float)SampleIndex * Phi);
        const float Azimuth = 2.0f * (float)PI * FractionalPhi;
        const float CosTheta = 1.0f - (2.0f * (float)SampleIndex + 1.0f) / (float)SampleCount;
        const float SinTheta = FMath::Sqrt(FMath::Clamp(1.0f - CosTheta * CosTheta, 0.0f, 1.0f));
        return FVector3f(FMath::Cos(Azimuth) * SinTheta, FMath::Sin(Azimuth) * SinTheta, CosTheta);
    }

    static FIntPoint ProbeTileOrigin(FIntPoint AtlasSize, int32 TileOuter, int32 ProbeLinear)
    {
        const int32 TilesPerRow = FMath::Max(1, AtlasSize.X / FMath::Max(1, TileOuter));
        return FIntPoint((ProbeLinear % TilesPerRow) * TileOuter, (ProbeLinear / TilesPerRow) * TileOuter);
    }

    // Per-probe relocation: from the trace's per-ray hit distances, push each probe off nearby surfaces (bounded
    // by DistanceCm) and flag probes surrounded by close geometry as inactive (buried, can't be relocated out).
    // Ray directions are the same probe-independent spherical-Fibonacci set the ray-gen traced. OutOffsets.xyz is
    // a world-space displacement (cm); OutOffsets.w = 1 active, 0 inactive. Diagnostic-only for P4.1.
    static void ComputeProbeRelocation(
        const TArray<FVector4f>& HitRadianceDistance,
        const FIntVector& ProbeCounts,
        int32 RaysPerProbe,
        float DistanceCm,
        TArray<FVector4f>& OutOffsets,
        int32& OutRelocated,
        int32& OutInactive,
        float& OutMeanOffsetCm)
    {
        const int32 ProbeCount = FMath::Max(1, ProbeCounts.X) * FMath::Max(1, ProbeCounts.Y) * FMath::Max(1, ProbeCounts.Z);
        const float Threshold = FMath::Max(1.0f, DistanceCm);
        const float MaxOffset = Threshold;

        TArray<FVector3f> RayDirs;
        RayDirs.SetNumUninitialized(RaysPerProbe);
        for (int32 R = 0; R < RaysPerProbe; ++R)
        {
            RayDirs[R] = SphericalFibonacciDir(R, RaysPerProbe);
        }

        OutOffsets.SetNumUninitialized(ProbeCount);
        OutRelocated = 0;
        OutInactive = 0;
        double OffsetSum = 0.0;

        for (int32 P = 0; P < ProbeCount; ++P)
        {
            FVector3f Push(0.0f, 0.0f, 0.0f);
            float MinHit = 1.0e30f;
            int32 CloseCount = 0;
            int32 HitCount = 0;
            for (int32 R = 0; R < RaysPerProbe; ++R)
            {
                const float d = HitRadianceDistance[(int64)P * RaysPerProbe + R].W;
                if (d > 0.0f)
                {
                    ++HitCount;
                    MinHit = FMath::Min(MinHit, d);
                    if (d < Threshold)
                    {
                        Push -= RayDirs[R] * (1.0f - d / Threshold); // push away from the close surface
                        ++CloseCount;
                    }
                }
            }

            FVector3f Offset(0.0f, 0.0f, 0.0f);
            if (CloseCount > 0)
            {
                const float Mag = FMath::Min(MaxOffset, FMath::Max(0.0f, Threshold - MinHit));
                Offset = Push.GetSafeNormal() * Mag;
            }

            // Surrounded by very-close geometry on almost every ray -> buried; relocation can't help, deactivate.
            const bool bBuried = HitCount > 0 && MinHit < 0.15f * Threshold && CloseCount >= (int32)(0.9f * RaysPerProbe);
            if (bBuried)
            {
                Offset = FVector3f(0.0f, 0.0f, 0.0f);
                ++OutInactive;
            }
            else if (!Offset.IsNearlyZero())
            {
                ++OutRelocated;
                OffsetSum += Offset.Size();
            }

            OutOffsets[P] = FVector4f(Offset.X, Offset.Y, Offset.Z, bBuried ? 0.0f : 1.0f);
        }

        OutMeanOffsetCm = OutRelocated > 0 ? (float)(OffsetSum / OutRelocated) : 0.0f;
    }

    static void WriteRGBA16FTexel(TArray<uint8>& Atlas, int32 TexelIndex, const FLinearColor& Color)
    {
        const FFloat16Color Half(Color);
        FMemory::Memcpy(Atlas.GetData() + TexelIndex * MBGI_RGBA16F_BYTES_PER_TEXEL, &Half, MBGI_RGBA16F_BYTES_PER_TEXEL);
    }

    // 1-texel border replication for correct hardware bilinear wrap; mirrors the editor baker.
    static void CopyTileBorders(TArray<uint8>& Atlas, FIntPoint AtlasSize, FIntPoint Origin, int32 OctSize)
    {
        const int32 Outer = OctSize + 2;
        auto CopyPixel = [&Atlas, AtlasSize](int32 DstX, int32 DstY, int32 SrcX, int32 SrcY)
        {
            if (DstX >= 0 && DstY >= 0 && DstX < AtlasSize.X && DstY < AtlasSize.Y && SrcX >= 0 && SrcY >= 0 && SrcX < AtlasSize.X && SrcY < AtlasSize.Y)
            {
                uint8* Dst = Atlas.GetData() + (DstY * AtlasSize.X + DstX) * MBGI_RGBA16F_BYTES_PER_TEXEL;
                const uint8* Src = Atlas.GetData() + (SrcY * AtlasSize.X + SrcX) * MBGI_RGBA16F_BYTES_PER_TEXEL;
                FMemory::Memcpy(Dst, Src, MBGI_RGBA16F_BYTES_PER_TEXEL);
            }
        };

        for (int32 I = 0; I < OctSize; ++I)
        {
            CopyPixel(Origin.X + 1 + I, Origin.Y, Origin.X + 1 + I, Origin.Y + 1);
            CopyPixel(Origin.X + 1 + I, Origin.Y + Outer - 1, Origin.X + 1 + I, Origin.Y + Outer - 2);
            CopyPixel(Origin.X, Origin.Y + 1 + I, Origin.X + 1, Origin.Y + 1 + I);
            CopyPixel(Origin.X + Outer - 1, Origin.Y + 1 + I, Origin.X + Outer - 2, Origin.Y + 1 + I);
        }

        CopyPixel(Origin.X, Origin.Y, Origin.X + 1, Origin.Y + 1);
        CopyPixel(Origin.X + Outer - 1, Origin.Y, Origin.X + Outer - 2, Origin.Y + 1);
        CopyPixel(Origin.X, Origin.Y + Outer - 1, Origin.X + 1, Origin.Y + Outer - 2);
        CopyPixel(Origin.X + Outer - 1, Origin.Y + Outer - 1, Origin.X + Outer - 2, Origin.Y + Outer - 2);
    }

    struct FPackStats
    {
        float MinSkyVis = 0.0f;
        float MeanSkyVis = 0.0f;
        float MaxSkyVis = 0.0f;
    };

    // Turns the per-ray radiance + hit distance into the runtime octahedral atlases. Pure CPU; runs on
    // the game thread after the render command has completed and the readback is available.
    static void PackAtlases_GameThread(
        const FMBGIDDGIDxrBakeInput& Input,
        const TArray<FVector4f>& RadianceDistance,
        FMBGIDDGIDxrBakeOutput& Output,
        FPackStats& OutStats)
    {
        const FIntVector Counts(
            FMath::Max(1, Input.ProbeCounts.X),
            FMath::Max(1, Input.ProbeCounts.Y),
            FMath::Max(1, Input.ProbeCounts.Z));
        const int32 ProbeCount = Counts.X * Counts.Y * Counts.Z;
        const int32 RaysPerProbe = FMath::Max(1, Input.RaysPerProbe);

        const int32 IrrOct = FMath::Max(1, Input.IrradianceOctSize);
        const int32 DistOct = FMath::Max(1, Input.DistanceOctSize);
        const int32 IrrOuter = IrrOct + 2;
        const int32 DistOuter = DistOct + 2;
        const FIntPoint IrrAtlasSize = Input.IrradianceAtlasSize;
        const FIntPoint DistAtlasSize = Input.DistanceAtlasSize;
        const float MaxTraceDistanceCm = FMath::Max(1.0f, Input.MaxTraceDistanceCm);
        const float IrradianceClamp = FMath::Max(1.0f, Input.IrradianceClamp);

        Output.IrradianceData.SetNumZeroed(IrrAtlasSize.X * IrrAtlasSize.Y * MBGI_RGBA16F_BYTES_PER_TEXEL);
        Output.DistanceData.SetNumZeroed(DistAtlasSize.X * DistAtlasSize.Y * MBGI_RGBA16F_BYTES_PER_TEXEL);

        // World-space ray directions (identical for every probe).
        TArray<FVector3f> RayDirections;
        RayDirections.SetNumUninitialized(RaysPerProbe);
        for (int32 R = 0; R < RaysPerProbe; ++R)
        {
            RayDirections[R] = SphericalFibonacciDir(R, RaysPerProbe);
        }

        // Rotation-only basis from LocalToWorld maps local octahedral directions into the world frame
        // the rays were traced in (matches the editor baker's TransformVectorNoScale).
        const FVector3f AxisX = Input.LocalToWorld.GetScaledAxis(EAxis::X).GetSafeNormal(UE_SMALL_NUMBER, FVector3f(1.0f, 0.0f, 0.0f));
        const FVector3f AxisY = Input.LocalToWorld.GetScaledAxis(EAxis::Y).GetSafeNormal(UE_SMALL_NUMBER, FVector3f(0.0f, 1.0f, 0.0f));
        const FVector3f AxisZ = Input.LocalToWorld.GetScaledAxis(EAxis::Z).GetSafeNormal(UE_SMALL_NUMBER, FVector3f(0.0f, 0.0f, 1.0f));

        auto BuildTexelDirs = [&](int32 OctSize)
        {
            TArray<FVector3f> Dirs;
            Dirs.SetNumUninitialized(OctSize * OctSize);
            for (int32 Y = 0; Y < OctSize; ++Y)
            {
                for (int32 X = 0; X < OctSize; ++X)
                {
                    const float U = OctSize > 1 ? (float)X / (float)(OctSize - 1) : 0.5f;
                    const float V = OctSize > 1 ? (float)Y / (float)(OctSize - 1) : 0.5f;
                    const FVector3f Local = OctaDecodeLocal(U, V);
                    Dirs[Y * OctSize + X] = (Local.X * AxisX + Local.Y * AxisY + Local.Z * AxisZ).GetSafeNormal(UE_SMALL_NUMBER, FVector3f(0.0f, 0.0f, 1.0f));
                }
            }
            return Dirs;
        };

        const TArray<FVector3f> IrrTexelDirs = BuildTexelDirs(IrrOct);
        const TArray<FVector3f> DistTexelDirs = BuildTexelDirs(DistOct);

        // Per-probe mean sky visibility for logging (each probe owns a disjoint slot).
        TArray<float> ProbeSkyVis;
        ProbeSkyVis.SetNumZeroed(ProbeCount);

        // Probes write to disjoint atlas tiles, so packing is embarrassingly parallel.
        ParallelFor(ProbeCount, [&](int32 ProbeLinear)
        {
            const int32 RayBase = ProbeLinear * RaysPerProbe;
            const FIntPoint IrrOrigin = ProbeTileOrigin(IrrAtlasSize, IrrOuter, ProbeLinear);
            const FIntPoint DistOrigin = ProbeTileOrigin(DistAtlasSize, DistOuter, ProbeLinear);

            // Distance moments (cosine^8 directional kernel, matching the editor distance path).
            for (int32 Y = 0; Y < DistOct; ++Y)
            {
                for (int32 X = 0; X < DistOct; ++X)
                {
                    const FVector3f& TexelDir = DistTexelDirs[Y * DistOct + X];
                    float MeanSum = 0.0f, MeanSqSum = 0.0f, HitSum = 0.0f, WeightSum = 0.0f;
                    for (int32 R = 0; R < RaysPerProbe; ++R)
                    {
                        const float NoD = FVector3f::DotProduct(TexelDir, RayDirections[R]);
                        if (NoD <= 0.0f)
                        {
                            continue;
                        }
                        const float Weight = FMath::Pow(NoD, 8.0f);
                        const float RawDistance = RadianceDistance[RayBase + R].W;
                        const bool bHit = RawDistance >= 0.0f;
                        const float DistanceCm = bHit ? RawDistance : MaxTraceDistanceCm;
                        const float NormDist = FMath::Clamp(DistanceCm / MaxTraceDistanceCm, 0.0f, 1.0f);
                        MeanSum += NormDist * Weight;
                        MeanSqSum += NormDist * NormDist * Weight;
                        HitSum += (bHit ? 1.0f : 0.0f) * Weight;
                        WeightSum += Weight;
                    }

                    const float Inv = WeightSum > UE_SMALL_NUMBER ? 1.0f / WeightSum : 0.0f;
                    const float Mean = WeightSum > UE_SMALL_NUMBER ? MeanSum * Inv : 1.0f;
                    const float MeanSq = WeightSum > UE_SMALL_NUMBER ? MeanSqSum * Inv : 1.0f;
                    const float HitRatio = WeightSum > UE_SMALL_NUMBER ? HitSum * Inv : 0.0f;

                    const int32 PixelIndex = (DistOrigin.Y + 1 + Y) * DistAtlasSize.X + (DistOrigin.X + 1 + X);
                    WriteRGBA16FTexel(Output.DistanceData, PixelIndex, FLinearColor(Mean, MeanSq, HitRatio, 1.0f));
                }
            }
            CopyTileBorders(Output.DistanceData, DistAtlasSize, DistOrigin, DistOct);

            // Bounced radiance → irradiance RGB and separable sky visibility → irradiance alpha, sharing
            // one cosine^1.5 directional kernel. RGB is the cosine-weighted mean outgoing radiance times PI
            // (matching the editor irradiance convention); missed rays carry zero bounce (the sky is the
            // separable alpha term). The denominator spans all hemisphere rays, so bounce is correctly
            // attenuated where rays escape to sky.
            float ProbeSkyVisSum = 0.0f;
            for (int32 Y = 0; Y < IrrOct; ++Y)
            {
                for (int32 X = 0; X < IrrOct; ++X)
                {
                    const FVector3f& TexelDir = IrrTexelDirs[Y * IrrOct + X];
                    FVector3f RadianceSum(0.0f, 0.0f, 0.0f);
                    float SkyVisSum = 0.0f, WeightSum = 0.0f;
                    for (int32 R = 0; R < RaysPerProbe; ++R)
                    {
                        const float NoD = FVector3f::DotProduct(TexelDir, RayDirections[R]);
                        if (NoD <= 0.0f)
                        {
                            continue;
                        }
                        const float Weight = FMath::Pow(NoD, 1.5f);
                        const FVector4f& Sample = RadianceDistance[RayBase + R];
                        RadianceSum += FVector3f(Sample.X, Sample.Y, Sample.Z) * Weight;
                        SkyVisSum += (Sample.W < 0.0f ? 1.0f : 0.0f) * Weight;
                        WeightSum += Weight;
                    }

                    const float Inv = WeightSum > UE_SMALL_NUMBER ? 1.0f / WeightSum : 0.0f;
                    const float SkyVis = FMath::Clamp(SkyVisSum * Inv, 0.0f, 1.0f);
                    ProbeSkyVisSum += SkyVis;

                    FLinearColor Irradiance(RadianceSum.X * Inv * UE_PI, RadianceSum.Y * Inv * UE_PI, RadianceSum.Z * Inv * UE_PI, 0.0f);
                    Irradiance = Irradiance.GetClamped(0.0f, IrradianceClamp);

                    const int32 PixelIndex = (IrrOrigin.Y + 1 + Y) * IrrAtlasSize.X + (IrrOrigin.X + 1 + X);
                    WriteRGBA16FTexel(Output.IrradianceData, PixelIndex, FLinearColor(Irradiance.R, Irradiance.G, Irradiance.B, SkyVis));
                }
            }
            CopyTileBorders(Output.IrradianceData, IrrAtlasSize, IrrOrigin, IrrOct);

            ProbeSkyVis[ProbeLinear] = ProbeSkyVisSum / (float)(IrrOct * IrrOct);
        });

        double SkyVisSum = 0.0;
        float MinSkyVis = FLT_MAX;
        float MaxSkyVis = 0.0f;
        for (const float V : ProbeSkyVis)
        {
            SkyVisSum += V;
            MinSkyVis = FMath::Min(MinSkyVis, V);
            MaxSkyVis = FMath::Max(MaxSkyVis, V);
        }
        OutStats.MeanSkyVis = ProbeCount > 0 ? (float)(SkyVisSum / (double)ProbeCount) : 0.0f;
        OutStats.MinSkyVis = ProbeCount > 0 ? MinSkyVis : 0.0f;
        OutStats.MaxSkyVis = MaxSkyVis;
    }

    // Uploads a packed RGBA16F irradiance atlas to a Texture2D so the next bounce can sample it as indirect.
    static FTextureRHIRef CreateAndUploadIrradianceTexture_RenderThread(FRHICommandListImmediate& RHICmdList, FIntPoint Size, const TArray<uint8>& Data)
    {
        if (Size.X <= 0 || Size.Y <= 0 || Data.Num() != Size.X * Size.Y * MBGI_RGBA16F_BYTES_PER_TEXEL)
        {
            return nullptr;
        }

        FRHITextureCreateDesc Desc = FRHITextureCreateDesc::Create2D(TEXT("MBGI_DxrPrevIrradiance"), Size.X, Size.Y, PF_FloatRGBA)
            .SetNumMips(1)
            .SetFlags(ETextureCreateFlags::ShaderResource);
        FTextureRHIRef Texture = RHICreateTexture(Desc);
        if (!Texture.IsValid())
        {
            return nullptr;
        }

        const uint32 SourceStride = (uint32)(Size.X * MBGI_RGBA16F_BYTES_PER_TEXEL);
        const FUpdateTextureRegion2D Region(0, 0, 0, 0, (uint32)Size.X, (uint32)Size.Y);
        RHICmdList.UpdateTexture2D(Texture, 0, Region, SourceStride, Data.GetData());
        return Texture;
    }
}
#endif // RHI_RAYTRACING

bool FMovableBakedGIDxrBake::BakeBlocking_GameThread(const FMBGIDDGIDxrBakeInput& Input, FMBGIDDGIDxrBakeOutput& Output, FText& OutError, float TimeoutSeconds, const FProgressCallback& Progress)
{
    check(IsInGameThread());

    Output.IrradianceData.Reset();
    Output.DistanceData.Reset();

#if !RHI_RAYTRACING
    OutError = FText::FromString(TEXT("Editor DXR bake is not available: this build was compiled without RHI_RAYTRACING support. Use a DX12 editor build with Hardware Ray Tracing enabled."));
    return false;
#else
    IConsoleVariable* RayTracingCVar = IConsoleManager::Get().FindConsoleVariable(TEXT("r.RayTracing"));
    const bool bRayTracingEnabled = RayTracingCVar && RayTracingCVar->GetInt() != 0;

    if (!GRHISupportsRayTracing || !GRHISupportsRayTracingShaders || !bRayTracingEnabled)
    {
        OutError = FText::FromString(TEXT("Editor DXR bake is not available: current RHI is not running with ray tracing support. Set Default RHI to DX12, enable Support Hardware Ray Tracing, restart the editor, and verify r.RayTracing=1."));
        return false;
    }

    if (!Input.World)
    {
        OutError = FText::FromString(TEXT("Editor DXR bake failed: no world was provided to the bake input."));
        return false;
    }

    // Gather static-mesh geometry on the game thread.
    TArray<MBGIDxrBake::FGatheredInstance> Gathered;
    MBGIDxrBake::GatherStaticMeshInstances_GameThread(Input, Gathered);

    if (Gathered.Num() == 0)
    {
        OutError = FText::FromString(TEXT("Editor DXR bake failed: no visible static-mesh geometry found in the world to trace against."));
        return false;
    }

    // Probe layout / trace parameters (captured by value into the render command).
    const FIntVector ProbeCounts = Input.ProbeCounts;
    const int32 RaysPerProbe = FMath::Clamp(Input.RaysPerProbe, 1, 8192);
    const FVector3f VolumeExtent = Input.VolumeLocalExtent;
    const FMatrix44f VolumeToWorld = Input.LocalToWorld;
    const float MaxTraceDistanceCm = FMath::Max(1.0f, Input.MaxTraceDistanceCm);

    // Single-bounce lighting for the ray-gen shader. The sun is gathered directly from the scene (the DXR
    // path does NOT use the deprecated CPU light collector); sky/ground/albedo remain internal scaffolding.
    MBGIDxrBake::FMBGIBakeShadingParams Shading;
    Shading.SkyColor = Input.SkyColor;
    Shading.GroundColor = Input.GroundColor;
    Shading.ConstAlbedo = Input.FallbackAlbedo;
    Shading.EnvironmentIntensity = Input.EnvironmentIntensity;
    Shading.DirectLightScale = Input.DirectLightIntensityScale;
    Shading.SunSoftnessRadians = Input.SunShadowSoftnessRadians;
    Shading.AoDistanceCm = Input.AmbientOcclusionDistanceCm;
    Shading.AoStrength = Input.AmbientOcclusionStrength;

    FVector3f SunDirection = FVector3f(0.0f, 0.0f, 1.0f);
    FVector3f SunColor = FVector3f(0.0f, 0.0f, 0.0f);
    MBGIDxrBake::GatherDirectionalLight_GameThread(Input.World, SunDirection, SunColor);
    Shading.SunDirection = SunDirection;
    Shading.SunColor = SunColor;

    // Multi-bounce: each pass re-traces the probes; passes after the first sample the previous pass's baked
    // irradiance atlas as indirect light. The TLAS is rebuilt per pass (cheap) to keep resource lifetimes simple.
    const int32 NumBounces = FMath::Clamp(Input.BounceCount, 1, 16);
    const FIntPoint IrradianceAtlasSize = Input.IrradianceAtlasSize;
    const int32 IrradianceOctSize = FMath::Max(1, Input.IrradianceOctSize);
    const FVector4f PrevAtlasInfo((float)IrradianceAtlasSize.X, (float)IrradianceAtlasSize.Y, (float)(IrradianceOctSize + 2), (float)IrradianceOctSize);
    const FVector4f WorldToVolumeRow0 = Input.WorldToVolumeRow0;
    const FVector4f WorldToVolumeRow1 = Input.WorldToVolumeRow1;
    const FVector4f WorldToVolumeRow2 = Input.WorldToVolumeRow2;
    FRHITexture* SkyEnvTexRHI = Input.SkyEnvironmentTexture.GetReference();
    const bool bHasSkyEnv = Input.SkyEnvironmentTexture.IsValid();

    // Phase 4 relocation: bounce 0 traces the grid (offsets bound to a 1-element dummy, gated off); after it we
    // create the real per-probe offset buffer so later bounces trace from grid + offset. StructuredBuffers are
    // created with their data via a resource array (persistent, no re-lock).
    const int32 RelocProbeCount = FMath::Max(1, ProbeCounts.X) * FMath::Max(1, ProbeCounts.Y) * FMath::Max(1, ProbeCounts.Z);
    FBufferRHIRef DummyOffsetBuffer;
    FShaderResourceViewRHIRef DummyOffsetSRV;
    ENQUEUE_RENDER_COMMAND(MBGI_DxrDummyProbeOffsets)(
        [&DummyOffsetBuffer, &DummyOffsetSRV](FRHICommandListImmediate& RHICmdList)
        {
            TResourceArray<FVector4f> ResArray;
            ResArray.Add(FVector4f(0.0f, 0.0f, 0.0f, 1.0f));
            FRHIResourceCreateInfo Info(TEXT("MBGI_DxrProbeOffsetsDummy"), &ResArray);
            DummyOffsetBuffer = RHICmdList.CreateStructuredBuffer(sizeof(FVector4f), sizeof(FVector4f), BUF_ShaderResource, Info);
            DummyOffsetSRV = RHICmdList.CreateShaderResourceView(DummyOffsetBuffer);
        });
    FlushRenderingCommands();
    FRHIShaderResourceView* DummyOffsetSRVRHI = DummyOffsetSRV.GetReference();
    FBufferRHIRef RealOffsetBuffer;
    FShaderResourceViewRHIRef RealOffsetSRV;
    FRHIShaderResourceView* RealOffsetSRVRHI = nullptr;
    TArray<FVector4f> ProbeOffsets;
    bool bOffsetsFilled = false;

    bool bBuilt = false;
    bool bTraced = false;
    int32 ValidInstances = 0;
    int64 TotalTriangles = 0;
    FString StageError;
    MBGIDxrBake::FProbeTraceStats Stats;
    TArray<int32> InstanceSegmentCounts;
    TArray<FRHIShaderResourceView*> InstanceTangentSRVs;
    TArray<FVector3f> InstanceAlbedo;
    TArray<FVector3f> InstanceEmissive;
    TArray<FVector4f> HitRadianceDistance;
    MBGIDxrBake::FPackStats PackStats;
    int64 TotalRays = 0;
    double HitRatio = 0.0;

    FTextureRHIRef PrevIrradianceTexture; // invalid on the first bounce

    for (int32 Bounce = 0; Bounce < NumBounces; ++Bounce)
    {
        // Drive the editor progress bar (no-op when no callback was supplied, e.g. non-editor callers).
        if (Progress)
        {
            Progress(Bounce, NumBounces);
        }

        const bool bHasPrev = Bounce > 0 && PrevIrradianceTexture.IsValid();
        FRHITexture* PrevTexRHI = PrevIrradianceTexture.GetReference();
        const bool bUseOffsets = Input.bProbeRelocation && bOffsetsFilled; // grid on bounce 0, relocated after
        FRHIShaderResourceView* OffsetSRVForBounce = bUseOffsets ? RealOffsetSRVRHI : DummyOffsetSRVRHI;

        bBuilt = false;
        bTraced = false;
        ValidInstances = 0;
        TotalTriangles = 0;
        StageError.Reset();
        Stats = MBGIDxrBake::FProbeTraceStats();
        InstanceSegmentCounts.Reset();
        InstanceTangentSRVs.Reset();
        InstanceAlbedo.Reset();
        InstanceEmissive.Reset();
        HitRadianceDistance.Reset();

        ENQUEUE_RENDER_COMMAND(MBGI_DxrBakeTrace)(
            [&bBuilt, &bTraced, &ValidInstances, &TotalTriangles, &StageError, &Stats, &InstanceSegmentCounts, &InstanceTangentSRVs, &InstanceAlbedo, &InstanceEmissive, &HitRadianceDistance,
             Gathered, ProbeCounts, RaysPerProbe, VolumeExtent, VolumeToWorld, MaxTraceDistanceCm, Shading,
             PrevTexRHI, PrevAtlasInfo, bHasPrev, WorldToVolumeRow0, WorldToVolumeRow1, WorldToVolumeRow2,
             SkyEnvTexRHI, bHasSkyEnv, OffsetSRVForBounce, bUseOffsets](FRHICommandListImmediate& RHICmdList)
            {
                FRayTracingSceneRHIRef Scene;
                FShaderResourceViewRHIRef SceneSRV;

                bBuilt = MBGIDxrBake::BuildTopLevelAccelerationStructure_RenderThread(
                    RHICmdList, Gathered, Scene, SceneSRV, ValidInstances, TotalTriangles, InstanceSegmentCounts, InstanceTangentSRVs, InstanceAlbedo, InstanceEmissive, StageError);

                if (bBuilt)
                {
                    bTraced = MBGIDxrBake::TraceProbes_RenderThread(
                        RHICmdList, Scene.GetReference(), SceneSRV.GetReference(), InstanceSegmentCounts, InstanceTangentSRVs, InstanceAlbedo, InstanceEmissive,
                        ProbeCounts, RaysPerProbe, VolumeExtent, VolumeToWorld, MaxTraceDistanceCm, Shading,
                        PrevTexRHI, PrevAtlasInfo, bHasPrev, WorldToVolumeRow0, WorldToVolumeRow1, WorldToVolumeRow2,
                        SkyEnvTexRHI, bHasSkyEnv, OffsetSRVForBounce, bUseOffsets,
                        HitRadianceDistance, Stats, StageError);
                }
            });

        FlushRenderingCommands();

        if (!bBuilt)
        {
            OutError = FText::FromString(FString::Printf(
                TEXT("MBGI DXR bake failed building acceleration structures: %s. Engine: %s."),
                *StageError, *FEngineVersion::Current().ToString()));
            return false;
        }

        if (!bTraced)
        {
            OutError = FText::FromString(FString::Printf(
                TEXT("MBGI DXR bake built the TLAS but the probe trace failed: %s."), *StageError));
            return false;
        }

        TotalRays = Stats.HitCount + Stats.MissCount;
        HitRatio = TotalRays > 0 ? double(Stats.HitCount) / double(TotalRays) : 0.0;

        if (HitRadianceDistance.Num() != TotalRays)
        {
            OutError = FText::FromString(FString::Printf(
                TEXT("MBGI DXR bake traced the probes but the radiance/distance readback was incomplete (%d of %lld rays)."),
                HitRadianceDistance.Num(), TotalRays));
            return false;
        }

        // Pack this bounce's per-ray radiance into the octahedral atlases (overwrites Output each pass).
        MBGIDxrBake::PackAtlases_GameThread(Input, HitRadianceDistance, Output, PackStats);

        UE_LOG(LogMovableBakedGIDxrBake, Log,
            TEXT("MBGI DXR bounce %d/%d: rays=%lld hitRatio=%.3f meanDist=%.1fcm skyVis[min=%.3f mean=%.3f max=%.3f]."),
            Bounce + 1, NumBounces, TotalRays, HitRatio, Stats.MeanHitDistanceCm, PackStats.MinSkyVis, PackStats.MeanSkyVis, PackStats.MaxSkyVis);

        // Phase 4: after the first (grid) bounce, compute per-probe relocation offsets from its hit distances and
        // upload them so the remaining bounces trace from the relocated positions.
        if (Input.bProbeRelocation && Bounce == 0 && !bOffsetsFilled)
        {
            int32 Relocated = 0;
            int32 Inactive = 0;
            float MeanOffsetCm = 0.0f;
            MBGIDxrBake::ComputeProbeRelocation(HitRadianceDistance, ProbeCounts, RaysPerProbe, Input.ProbeRelocationDistanceCm,
                ProbeOffsets, Relocated, Inactive, MeanOffsetCm);
            UE_LOG(LogMovableBakedGIDxrBake, Display,
                TEXT("MBGI DXR probe relocation: %d relocated (mean %.1fcm), %d deactivated of %d probes (threshold %.0fcm)."),
                Relocated, MeanOffsetCm, Inactive, ProbeOffsets.Num(), Input.ProbeRelocationDistanceCm);

            const TArray<FVector4f> OffsetsCopy = ProbeOffsets;
            ENQUEUE_RENDER_COMMAND(MBGI_DxrCreateRealProbeOffsets)(
                [&RealOffsetBuffer, &RealOffsetSRV, OffsetsCopy](FRHICommandListImmediate& RHICmdList)
                {
                    TResourceArray<FVector4f> ResArray;
                    ResArray.Append(OffsetsCopy);
                    FRHIResourceCreateInfo Info(TEXT("MBGI_DxrProbeOffsets"), &ResArray);
                    RealOffsetBuffer = RHICmdList.CreateStructuredBuffer(sizeof(FVector4f), (uint32)OffsetsCopy.Num() * sizeof(FVector4f), BUF_ShaderResource, Info);
                    RealOffsetSRV = RHICmdList.CreateShaderResourceView(RealOffsetBuffer);
                });
            FlushRenderingCommands();
            RealOffsetSRVRHI = RealOffsetSRV.GetReference();
            bOffsetsFilled = true;
        }

        // Upload this bounce's irradiance so the next pass can sample it as indirect light.
        if (Bounce < NumBounces - 1)
        {
            const TArray<uint8> IrradianceCopy = Output.IrradianceData;
            const FIntPoint UploadSize = IrradianceAtlasSize;
            FTextureRHIRef NextTexture;
            ENQUEUE_RENDER_COMMAND(MBGI_DxrUploadIrradiance)(
                [&NextTexture, IrradianceCopy, UploadSize](FRHICommandListImmediate& RHICmdList)
                {
                    NextTexture = MBGIDxrBake::CreateAndUploadIrradianceTexture_RenderThread(RHICmdList, UploadSize, IrradianceCopy);
                });
            FlushRenderingCommands();
            PrevIrradianceTexture = NextTexture;
        }
    }

    // Phase 4 (P4.3): store the per-probe offsets (xyz world cm, w active) as an RGBA16F row the runtime uploads
    // and samples by probe linear index. Empty when relocation is off, so the runtime falls back to the grid.
    Output.ProbeOffsetData.Reset();
    if (Input.bProbeRelocation && ProbeOffsets.Num() == RelocProbeCount)
    {
        Output.ProbeOffsetData.SetNumUninitialized(RelocProbeCount * MBGI_RGBA16F_BYTES_PER_TEXEL);
        for (int32 P = 0; P < RelocProbeCount; ++P)
        {
            const FVector4f& O = ProbeOffsets[P];
            MBGIDxrBake::WriteRGBA16FTexel(Output.ProbeOffsetData, P, FLinearColor(O.X, O.Y, O.Z, O.W));
        }
    }

    UE_LOG(LogMovableBakedGIDxrBake, Log,
        TEXT("MBGI DXR multi-bounce complete: bounces=%d instances=%d triangles=%lld irradianceBytes=%d distanceBytes=%d."),
        NumBounces, ValidInstances, TotalTriangles, Output.IrradianceData.Num(), Output.DistanceData.Num());

    return true;
#endif
}
