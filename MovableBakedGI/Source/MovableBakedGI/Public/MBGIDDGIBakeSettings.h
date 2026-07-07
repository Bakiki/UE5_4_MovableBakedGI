#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "MBGIDDGIBakeSettings.generated.h"

UENUM(BlueprintType)
enum class EMBGIDDGIBakeBackend : uint8
{
    /** Reference/editor fallback only. Production target is the validated Editor DXR backend. */
    CpuSceneTrace UMETA(DisplayName="CPU Reference Scene Trace"),

    /** Phase-A visible target. The backend intentionally fails until the UE 5.4 DXR adapter is implemented against validated API. */
    EditorDxrRayTracing UMETA(DisplayName="Editor DXR Ray Tracing (Phase A Adapter Required)"),

    /** Editor-only probe cubemap capture. RGB stores HDR scene color, A stores scene depth, then fix33 ray-data update builds DDGI atlases. */
    EditorProbeCubeCaptureRGBA UMETA(DisplayName="Editor Raster Probe Cube Capture RGBA"),

    /** Removed from active UI/build path. Kept as enum value only so old assets can deserialize. */
    GpuSceneCapture UMETA(Hidden, DisplayName="Removed Deprecated GPU Scene Capture")
};

UCLASS(BlueprintType)
class MOVABLEBAKEDGI_API UMBGIDDGIBakeSettings : public UDataAsset
{
    GENERATED_BODY()

public:
    /** Editor-only bake backend. Phase A defaults to CPU Reference so old/fake DXR and SceneCapture paths are not run by accident. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake")
    EMBGIDDGIBakeBackend BakeBackend = EMBGIDDGIBakeBackend::CpuSceneTrace;

    /** CPU-trace sample budget. Editor DXR uses DxrRaysPerProbe instead. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake", meta=(ClampMin="8", ClampMax="4096", EditCondition="BakeBackend==EMBGIDDGIBakeBackend::CpuSceneTrace"))
    int32 RaysPerProbe = 256;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake", meta=(ClampMin="1", ClampMax="4"))
    int32 BounceCount = 1;

    /** Parallelizes the CPU reference bake across probes. Uses deterministic per-texel random streams; disable only when debugging collision/threading issues in custom editor builds. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|CPU Reference", meta=(EditCondition="BakeBackend==EMBGIDDGIBakeBackend::CpuSceneTrace"))
    bool bParallelCpuBake = true;

    /** Minimum probe count before CPU bake work is split across worker threads. Small volumes stay serial to avoid task overhead. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|CPU Reference", meta=(ClampMin="1", ClampMax="4096", EditCondition="BakeBackend==EMBGIDDGIBakeBackend::CpuSceneTrace"))
    int32 ParallelProbeThreshold = 32;

    /** DXR ray budget per probe for the production Editor DXR bake path. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|Editor DXR", meta=(ClampMin="64", ClampMax="8192", EditCondition="BakeBackend==EMBGIDDGIBakeBackend::EditorDxrRayTracing"))
    int32 DxrRaysPerProbe = 1024;

    /** DXR bounce budget for the production Editor DXR bake path. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|Editor DXR", meta=(ClampMin="1", ClampMax="4", EditCondition="BakeBackend==EMBGIDDGIBakeBackend::EditorDxrRayTracing"))
    int32 DxrBounceCount = 2;

    /** Exclude actors/components containing SkeletalMeshComponents from the Editor DXR bake. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|Editor DXR", meta=(EditCondition="BakeBackend==EMBGIDDGIBakeBackend::EditorDxrRayTracing"))
    bool bExcludeSkeletalMeshesFromDxrBake = true;

    /** Serialized compatibility only. Removed from active UI/build path; SceneCapture is not a valid GI bake source. */
    UPROPERTY()
    int32 CaptureResolution = 64;

    /** Serialized compatibility only. Removed from active UI/build path; SceneCapture is not a valid GI bake source. */
    UPROPERTY()
    float CaptureLightingScale = 1.0f;

    /** Serialized compatibility only. Removed from active UI/build path; SceneCapture is not a valid GI bake source. */
    UPROPERTY()
    bool bExcludeSkeletalMeshesFromGpuBake = true;

    /** SceneCaptureCube face resolution for Editor Probe Cube Capture RGBA. Kept deliberately small because this path bakes many probes and reads six faces per probe. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|Probe Cube Capture", meta=(ClampMin="4", ClampMax="16", UIMin="4", UIMax="16", EditCondition="BakeBackend==EMBGIDDGIBakeBackend::EditorProbeCubeCaptureRGBA"))
    int32 ProbeCaptureCubeResolution = 8;


    /** Deprecated compatibility toggle. The SceneCaptureCube backend now hard-disables PathTracing because UE 5.4 D3D12 descriptor heaps OOM with PathTracing SceneCaptureCube. */
    UPROPERTY()
    bool bProbeCaptureUsePathTracing = false;

    /** Requested capture iterations per probe. Effective samples are currently clamped to 1; multisample SceneCapture accumulation is not used in this safe backend. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|Probe Cube Capture", meta=(ClampMin="1", ClampMax="4", UIMin="1", UIMax="4", EditCondition="BakeBackend==EMBGIDDGIBakeBackend::EditorProbeCubeCaptureRGBA"))
    int32 ProbeCaptureSamplesPerProbe = 1;

    /** Interprets capture alpha as view-depth and converts it to ray-length per cube pixel. Disable only if alpha is already true ray distance. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|Probe Cube Capture", meta=(EditCondition="BakeBackend==EMBGIDDGIBakeBackend::EditorProbeCubeCaptureRGBA"))
    bool bProbeCaptureCorrectViewDepthToRayDistance = true;

    /** Alpha/depth values at or above this threshold are treated as sky/miss rays. Half-float render targets commonly return 65504 for far/no-hit. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|Probe Cube Capture", meta=(ClampMin="1000.0", EditCondition="BakeBackend==EMBGIDDGIBakeBackend::EditorProbeCubeCaptureRGBA"))
    float ProbeCaptureMissDepthThresholdCm = 65000.0f;

    /** RGB capture multiplier. Keep at 1.0 for physically authored scenes; useful only to match existing project exposure conventions. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|Probe Cube Capture", meta=(ClampMin="0.0", UIMin="0.0", UIMax="4.0", EditCondition="BakeBackend==EMBGIDDGIBakeBackend::EditorProbeCubeCaptureRGBA"))
    float ProbeCaptureRadianceScale = 1.0f;

    /** Number of probes processed per editor tick for SceneCapture backend. Keep at 1 to avoid D3D12 descriptor heap spikes. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|Probe Cube Capture", meta=(ClampMin="1", ClampMax="16", UIMin="1", UIMax="4", EditCondition="BakeBackend==EMBGIDDGIBakeBackend::EditorProbeCubeCaptureRGBA"))
    int32 ProbeCaptureProbesPerEditorTick = 1;

    /** Probe-space angular prefilter. This is not a screen blur; it stabilizes the octahedral irradiance representation and removes star-shaped direction quantization artifacts. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|Advanced", meta=(ClampMin="0", ClampMax="4"))
    int32 IrradianceAngularFilterPasses = 2;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|Advanced", meta=(ClampMin="0.0", ClampMax="1.0", UIMin="0.0", UIMax="1.0"))
    float IrradianceAngularFilterStrength = 0.65f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|Advanced", meta=(ClampMin="1.0", UIMin="1.0", UIMax="128.0"))
    float IrradianceClamp = 32.0f;

    /** Per-ray luminance clamp before irradiance integration. This is bake-time firefly rejection, not a screen-space blur or runtime hack. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|Validation", meta=(ClampMin="0.0", UIMin="0.0", UIMax="128.0"))
    float FireflyLuminanceClamp = 16.0f;

    /** Reject the bake if the generated atlas contains NaN/Inf or invalid negative distance moments. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|Validation")
    bool bValidateBakeOutput = true;

    /** Write one concise stats line to the Output Log after a successful bake. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|Validation")
    bool bLogBakeStats = true;

    /** Optional: write Saved/MovableBakedGI/<Asset>_State_##_BakeStats.json after successful bakes. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|Validation")
    bool bWriteBakeStatsJson = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake")
    int32 RandomSeed = 1337;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake", meta=(ClampMin="100.0"))
    float MaxTraceDistanceCm = 10000.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake")
    FLinearColor SkyColor = FLinearColor(0.34f, 0.46f, 0.72f, 1.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake")
    FLinearColor GroundColor = FLinearColor(0.78f, 0.66f, 0.50f, 1.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake", meta=(ClampMin="0.0", UIMin="0.0", UIMax="4.0"))
    float EnvironmentIntensity = 0.35f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake")
    FLinearColor FallbackAlbedo = FLinearColor(0.8f, 0.8f, 0.8f, 1.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake", meta=(ClampMin="0.0", UIMin="0.0", UIMax="8.0"))
    float DirectLightIntensityScale = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake")
    bool bUseDirectionalLights = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake")
    bool bTraceDirectionalLightShadows = true;

    UFUNCTION(BlueprintCallable, Category="Static DDGI|Bake")
    int64 ComputeSettingsHash() const;
};
