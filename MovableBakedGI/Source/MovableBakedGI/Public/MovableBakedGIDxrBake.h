#pragma once

#include "CoreMinimal.h"
#include "RHIResources.h"

/**
 * Editor-only DXR bake bridge.
 * Runtime VR rendering never calls this path; it only consumes the DataAsset produced by the bake.
 */
struct FMBGIDDGIDxrBakeInput
{
    FIntVector ProbeCounts = FIntVector(1, 1, 1);
    FVector3f VolumeLocalExtent = FVector3f(100.0f, 100.0f, 100.0f);
    FMatrix44f LocalToWorld = FMatrix44f::Identity;

    FIntPoint IrradianceAtlasSize = FIntPoint(1, 1);
    FIntPoint DistanceAtlasSize = FIntPoint(1, 1);
    int32 IrradianceOctSize = 8;
    int32 DistanceOctSize = 16;

    int32 RaysPerProbe = 1024;
    int32 BounceCount = 1;
    int32 RandomSeed = 1337;
    float MaxTraceDistanceCm = 10000.0f;
    float IrradianceClamp = 32.0f;

    FVector3f SkyColor = FVector3f(0.34f, 0.46f, 0.72f);
    FVector3f GroundColor = FVector3f(0.78f, 0.66f, 0.50f);
    float EnvironmentIntensity = 0.35f;

    FVector3f DirectionalLightDirection = FVector3f(0.0f, 0.0f, 1.0f); // direction from shaded point toward light
    FVector3f DirectionalLightColor = FVector3f(1.0f, 1.0f, 1.0f);
    float DirectLightIntensityScale = 1.0f;

    bool bExcludeSkeletalMeshes = true;
};

struct FMBGIDDGIDxrBakeOutput
{
    TArray<uint8> IrradianceData;
    TArray<uint8> DistanceData;
};

class MOVABLEBAKEDGI_API FMovableBakedGIDxrBake
{
public:
    static void Initialize();
    static void Shutdown();

    /** Submits a blocking editor bake request. Requires an active editor viewport render with ray tracing enabled. */
    static bool BakeBlocking_GameThread(const FMBGIDDGIDxrBakeInput& Input, FMBGIDDGIDxrBakeOutput& Output, FText& OutError, float TimeoutSeconds = 120.0f);
};
