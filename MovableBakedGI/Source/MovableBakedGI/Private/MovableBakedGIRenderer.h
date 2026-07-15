#pragma once

#include "CoreMinimal.h"
#include "RHIResources.h"
#include "SceneViewExtension.h"
#include "MBGIStaticDDGIAsset.h" // EMBGIDDGIState formats (EMBGIAtlasFormat) carried in the upload payload

class FSceneView;
class FSceneViewFamily;
class FSceneInterface;
class FRDGBuilder;
struct FPostProcessingInputs;

struct FMBGIStaticDDGIUploadPayload
{
    uint32 RuntimeHash = 0;
    FIntPoint IrradianceAtlasSize = FIntPoint::ZeroValue;
    FIntPoint DistanceAtlasSize = FIntPoint::ZeroValue;
    TArray<uint8> IrradianceA;
    TArray<uint8> DistanceA;
    TArray<uint8> IrradianceB;
    TArray<uint8> DistanceB;
    // Stored pixel format of each atlas byte array. A and B come from different states that may have been baked
    // with compression on/off independently, so each is tracked separately. RGBA16F = raw; BC6H = irradiance
    // block-compressed; BC7 = distance block-compressed. Drives the runtime texture format + upload stride.
    EMBGIAtlasFormat IrradianceFormatA = EMBGIAtlasFormat::RGBA16F;
    EMBGIAtlasFormat DistanceFormatA = EMBGIAtlasFormat::RGBA16F;
    EMBGIAtlasFormat IrradianceFormatB = EMBGIAtlasFormat::RGBA16F;
    EMBGIAtlasFormat DistanceFormatB = EMBGIAtlasFormat::RGBA16F;
    TArray<uint8> ProbeOffsetData; // one RGBA16F texel per probe (xyz world offset cm, w active); empty = grid
    int32 ProbeCount = 0;          // number of probes = width of the offset texture
};

struct FMBGIStaticDDGIRenderState
{
    uint32 VolumeId = 0;
    uint32 RuntimeHash = 0;
    int32 Priority = 0;
    const FSceneInterface* SourceScene = nullptr;

    FTextureRHIRef IrradianceA;
    FTextureRHIRef DistanceA;
    FTextureRHIRef IrradianceB;
    FTextureRHIRef DistanceB;
    FTextureRHIRef RuntimeSkyTexture; // equirect sky (from SkyMaterial) for the outside-volume fill; null = flat
    FTextureRHIRef ProbeOffsetTexture; // per-probe relocation (probeCount x 1 RGBA16F); null = probes on grid

    FIntVector ProbeCounts = FIntVector(1, 1, 1);
    FIntPoint IrradianceAtlasSize = FIntPoint(1, 1);
    FIntPoint DistanceAtlasSize = FIntPoint(1, 1);
    int32 IrradianceOctSize = 8;
    int32 DistanceOctSize = 16;
    float MaxTraceDistanceCm = 10000.0f;

    FVector4f Params = FVector4f(1.0f, 1.0f, 0.0f, 0.0f); // x=intensity, y=normal bias cm, z=view bias cm, w=has B
    FVector4f BlendParams = FVector4f(0.0f, 0.0f, 0.0f, 0.0f); // x=blend alpha, y=debug mode, z=has A, w=reserved
    FVector4f SkyLightParams = FVector4f(0.0f, 0.0f, 0.0f, 0.0f); // xyz=sky colour (linear), w=sky fill intensity scale
    float SkyExcludeFromBox = 0.0f; // 0..1: how much the sky fill fades out inside the volume
    FVector4f WorldToVolumeRow0 = FVector4f(1.0f, 0.0f, 0.0f, 0.0f);
    FVector4f WorldToVolumeRow1 = FVector4f(0.0f, 1.0f, 0.0f, 0.0f);
    FVector4f WorldToVolumeRow2 = FVector4f(0.0f, 0.0f, 1.0f, 0.0f);

    // Probe-grid basis in WORLD space, for the debug-probe visualization (impostor spheres drawn by the
    // SVE, mirroring UE's Volumetric Lightmap visualizer). Probe (0,0,0) sits at GridWorldOrigin; probe
    // (i,j,k) at Origin + (i/(Cx-1))*AxisX + (j/(Cy-1))*AxisY + (k/(Cz-1))*AxisZ, then shifted by its
    // per-probe ProbeOffsetTexture relocation (world cm). Matches the Lerp(-Extent,+Extent) placement.
    FVector4f ProbeGridWorldOrigin = FVector4f(0.0f, 0.0f, 0.0f, 0.0f);
    FVector4f ProbeGridWorldAxisX = FVector4f(1.0f, 0.0f, 0.0f, 0.0f);
    FVector4f ProbeGridWorldAxisY = FVector4f(0.0f, 1.0f, 0.0f, 0.0f);
    FVector4f ProbeGridWorldAxisZ = FVector4f(0.0f, 0.0f, 1.0f, 0.0f);
};

/**
 * Self-contained runtime injection point. This SceneViewExtension composites prebaked Static
 * DDGI into HDR SceneColor at PrePostProcessPass_RenderThread, reading GBufferA (normal),
 * GBufferC (base color) and SceneDepth from the public FPostProcessingInputs scene-texture
 * uniform buffer. It uses only Public/Internal engine headers, so the runtime module builds
 * against a binary engine (no Renderer/Private, no FGlobalIlluminationPluginDelegates).
 */
class FMovableBakedGISceneViewExtension final : public FSceneViewExtensionBase
{
public:
    explicit FMovableBakedGISceneViewExtension(const FAutoRegister& AutoRegister);

    //~ FSceneViewExtensionBase (game-thread setup hooks are unused; we only inject on the render thread)
    virtual void SetupViewFamily(FSceneViewFamily& InViewFamily) override {}
    virtual void SetupView(FSceneViewFamily& InViewFamily, FSceneView& InView) override {}
    virtual void BeginRenderViewFamily(FSceneViewFamily& InViewFamily) override {}
    virtual void PrePostProcessPass_RenderThread(FRDGBuilder& GraphBuilder, const FSceneView& View, const FPostProcessingInputs& Inputs) override;
};

/**
 * Owns the SceneViewExtension lifetime and the render-thread volume-state store. The static
 * *_RenderThread entry points are the contract used by AMovableBakedGIVolumeComponent to push
 * baked probe atlases to the GPU; they are independent of the injection mechanism.
 */
class FMovableBakedGIRenderer
{
public:
    FMovableBakedGIRenderer();
    ~FMovableBakedGIRenderer();

    void Initialize();
    void Deinitialize();

    static void SetVolumeState_RenderThread(const FMBGIStaticDDGIRenderState& State, TSharedPtr<FMBGIStaticDDGIUploadPayload, ESPMode::ThreadSafe> UploadPayload);
    static void RemoveVolumeState_RenderThread(uint32 VolumeId);
    static void ClearVolumeStates_RenderThread();

private:
    TSharedPtr<FMovableBakedGISceneViewExtension, ESPMode::ThreadSafe> SceneViewExtension;
};
