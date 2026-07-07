#pragma once

#include "CoreMinimal.h"
#include "RHIResources.h"

class FScene;
class FSceneInterface;
class FViewInfo;
class FRDGBuilder;
class FGlobalIlluminationPluginResources;

struct FMBGIStaticDDGIUploadPayload
{
    uint32 RuntimeHash = 0;
    FIntPoint IrradianceAtlasSize = FIntPoint::ZeroValue;
    FIntPoint DistanceAtlasSize = FIntPoint::ZeroValue;
    TArray<uint8> IrradianceA;
    TArray<uint8> DistanceA;
    TArray<uint8> IrradianceB;
    TArray<uint8> DistanceB;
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

    FIntVector ProbeCounts = FIntVector(1, 1, 1);
    FIntPoint IrradianceAtlasSize = FIntPoint(1, 1);
    FIntPoint DistanceAtlasSize = FIntPoint(1, 1);
    int32 IrradianceOctSize = 8;
    int32 DistanceOctSize = 16;
    float MaxTraceDistanceCm = 10000.0f;

    FVector4f Params = FVector4f(1.0f, 1.0f, 0.0f, 0.0f); // x=intensity, y=normal bias cm, z=view bias cm, w=has B
    FVector4f BlendParams = FVector4f(0.0f, 0.0f, 0.0f, 0.0f); // x=blend alpha, y=debug mode, z=has A, w=reserved
    FVector4f WorldToVolumeRow0 = FVector4f(1.0f, 0.0f, 0.0f, 0.0f);
    FVector4f WorldToVolumeRow1 = FVector4f(0.0f, 1.0f, 0.0f, 0.0f);
    FVector4f WorldToVolumeRow2 = FVector4f(0.0f, 0.0f, 1.0f, 0.0f);
};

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
    static void RenderDiffuseIndirectLight(
        const FScene& Scene,
        const FViewInfo& View,
        FRDGBuilder& GraphBuilder,
        FGlobalIlluminationPluginResources& Resources);

private:
    FDelegateHandle RenderDiffuseIndirectLightHandle;
};
