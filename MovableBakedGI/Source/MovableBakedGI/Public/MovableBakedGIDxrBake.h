#pragma once

#include "CoreMinimal.h"
#include "RHIResources.h"
#include "Templates/Function.h"

class UWorld;
class UMaterialInterface;

/**
 * Editor-only DXR bake bridge.
 * Runtime VR rendering never calls this path; it only consumes the DataAsset produced by the bake.
 */
struct FMBGIDDGIDxrBakeInput
{
    /** World whose static-mesh geometry is traced. Set by the editor bake dispatcher. */
    const UWorld* World = nullptr;

    FIntVector ProbeCounts = FIntVector(1, 1, 1);
    FVector3f VolumeLocalExtent = FVector3f(100.0f, 100.0f, 100.0f);
    FMatrix44f LocalToWorld = FMatrix44f::Identity;

    // World position/normal -> volume NDC (rows of GetWorldToVolumeNDC), used to sample the previous
    // bounce's irradiance atlas during multi-bounce. Must match the runtime's WorldToVolume rows.
    FVector4f WorldToVolumeRow0 = FVector4f(1.0f, 0.0f, 0.0f, 0.0f);
    FVector4f WorldToVolumeRow1 = FVector4f(0.0f, 1.0f, 0.0f, 0.0f);
    FVector4f WorldToVolumeRow2 = FVector4f(0.0f, 0.0f, 1.0f, 0.0f);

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
    FVector3f FallbackAlbedo = FVector3f(0.8f, 0.8f, 0.8f); // used when a material has no resolvable base colour

    // Equirectangular sky radiance texture (UV = lat/long), rendered editor-side from the volume's SkyMaterial.
    // When valid, probe rays that miss all geometry sample it as incoming sky radiance (directional, occlusion-
    // aware, bounced), and the analytic sky/ground ambient is disabled. Invalid = flat/analytic sky as before.
    FTextureRHIRef SkyEnvironmentTexture;

    // Per-material average base colour + emissive (linear), flattened editor-side. The bake gather looks up
    // each instance's material[0] here; unresolved materials fall back to FallbackAlbedo / black emissive.
    // NOTE: MaterialAlbedo is already post-multiplied by DiffuseBoost and clamped below 1.0 by the editor
    // dispatcher, so the bake path itself needs no further boost handling.
    TMap<const UMaterialInterface*, FVector3f> MaterialAlbedo;
    TMap<const UMaterialInterface*, FVector3f> MaterialEmissive;

    // Probe relocation (Phase 4): push probes off nearby geometry and deactivate buried ones.
    bool bProbeRelocation = false;
    float ProbeRelocationDistanceCm = 50.0f;

    // Bake-time look controls for the ray-traced sun shadow + ambient occlusion.
    float SunShadowSoftnessRadians = 0.04f;  // sun penumbra half-angle
    float AmbientOcclusionDistanceCm = 1500.0f;
    float AmbientOcclusionStrength = 1.0f;   // 0..1

    FVector3f DirectionalLightDirection = FVector3f(0.0f, 0.0f, 1.0f); // direction from shaded point toward light
    FVector3f DirectionalLightColor = FVector3f(1.0f, 1.0f, 1.0f);
    float DirectLightIntensityScale = 1.0f;

    bool bExcludeSkeletalMeshes = true;
};

struct FMBGIDDGIDxrBakeOutput
{
    TArray<uint8> IrradianceData;
    TArray<uint8> DistanceData;
    // Per-probe relocation, one RGBA16F texel per probe (xyz = world offset cm, w = active). Empty = no relocation.
    TArray<uint8> ProbeOffsetData;
};

class MOVABLEBAKEDGI_API FMovableBakedGIDxrBake
{
public:
    static void Initialize();
    static void Shutdown();

    /**
     * Optional bake-progress callback, invoked on the game thread at the start of each bounce pass
     * as (BounceIndex, NumBounces). Lets the editor drive a progress bar without the runtime bake
     * taking on any UI / SlowTask dependency (this is a pure-Core TFunction).
     */
    using FProgressCallback = TFunction<void(int32 /*BounceIndex*/, int32 /*NumBounces*/)>;

    /** Submits a blocking editor bake request. Requires an active editor viewport render with ray tracing enabled. */
    static bool BakeBlocking_GameThread(const FMBGIDDGIDxrBakeInput& Input, FMBGIDDGIDxrBakeOutput& Output, FText& OutError, float TimeoutSeconds = 120.0f, const FProgressCallback& Progress = FProgressCallback());
};
