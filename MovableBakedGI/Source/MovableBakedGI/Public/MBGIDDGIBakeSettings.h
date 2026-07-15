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
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake", meta=(ClampMin="8", ClampMax="4096", EditCondition="BakeBackend==EMBGIDDGIBakeBackend::CpuSceneTrace", EditConditionHides))
    int32 RaysPerProbe = 256;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake", meta=(ClampMin="1", ClampMax="4"))
    int32 BounceCount = 1;

    /** Parallelizes the CPU reference bake across probes. Uses deterministic per-texel random streams; disable only when debugging collision/threading issues in custom editor builds. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|CPU Reference", meta=(EditCondition="BakeBackend==EMBGIDDGIBakeBackend::CpuSceneTrace", EditConditionHides))
    bool bParallelCpuBake = true;

    /** Minimum probe count before CPU bake work is split across worker threads. Small volumes stay serial to avoid task overhead. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|CPU Reference", meta=(ClampMin="1", ClampMax="4096", EditCondition="BakeBackend==EMBGIDDGIBakeBackend::CpuSceneTrace", EditConditionHides))
    int32 ParallelProbeThreshold = 32;

    /** DXR ray budget per probe for the production Editor DXR bake path. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|Editor DXR", meta=(ClampMin="64", ClampMax="8192", EditCondition="BakeBackend==EMBGIDDGIBakeBackend::EditorDxrRayTracing", EditConditionHides))
    int32 DxrRaysPerProbe = 1024;

    /** DXR bounce count. Each bounce re-traces the probes, feeding the previous pass's baked irradiance back
     *  as indirect light. Most energy arrives by bounce 3-4; higher just costs bake time (linear per bounce). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|Editor DXR", meta=(ClampMin="1", ClampMax="16", EditCondition="BakeBackend==EMBGIDDGIBakeBackend::EditorDxrRayTracing", EditConditionHides))
    int32 DxrBounceCount = 4;

    /** Exclude actors/components containing SkeletalMeshComponents from the Editor DXR bake. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|Editor DXR", meta=(EditCondition="BakeBackend==EMBGIDDGIBakeBackend::EditorDxrRayTracing", EditConditionHides))
    bool bExcludeSkeletalMeshesFromDxrBake = true;

    /** Editor DXR bounce: sun soft-shadow penumbra in degrees. 0 = razor-sharp shadows, larger = softer. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|Editor DXR|Lighting", meta=(ClampMin="0.0", ClampMax="20.0", UIMin="0.0", UIMax="8.0", EditCondition="BakeBackend==EMBGIDDGIBakeBackend::EditorDxrRayTracing", EditConditionHides))
    float DxrSunShadowSoftnessDegrees = 2.3f;

    /** Editor DXR bounce: ambient-occlusion reach in cm. Larger = deeper enclosed areas go dark; smaller = only local contact darkening. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|Editor DXR|Lighting", meta=(ClampMin="1.0", UIMin="50.0", UIMax="5000.0", EditCondition="BakeBackend==EMBGIDDGIBakeBackend::EditorDxrRayTracing", EditConditionHides))
    float DxrAmbientOcclusionDistanceCm = 1500.0f;

    /** Editor DXR bounce: how strongly enclosed areas lose their ambient fill. 0 = no occlusion, 1 = full ambient occlusion. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|Editor DXR|Lighting", meta=(ClampMin="0.0", ClampMax="1.0", UIMin="0.0", UIMax="1.0", EditCondition="BakeBackend==EMBGIDDGIBakeBackend::EditorDxrRayTracing", EditConditionHides))
    float DxrAmbientOcclusionStrength = 1.0f;

    /** Editor DXR bounce: multiplier on each material's average albedo used for light propagation (a "diffuse boost").
     *  Real materials are often physically dark (~0.2), which starves a few-bounce solution; boosting the bounce
     *  albedo restores lively, coloured inter-reflection while keeping surface hue. It only affects how light
     *  bounces, not the final surface colour. Boosted albedo is clamped below 1.0 so multi-bounce stays stable
     *  (albedo >= 1 makes energy diverge). 1 = physical, 2-4 = progressively brighter bounce. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|Editor DXR|Lighting", meta=(DisplayName="Diffuse (Colour) Boost", ClampMin="1.0", ClampMax="8.0", UIMin="1.0", UIMax="5.0", EditCondition="BakeBackend==EMBGIDDGIBakeBackend::EditorDxrRayTracing", EditConditionHides))
    float DxrDiffuseBoost = 2.5f;

    /** Editor DXR bounce: a tiny per-material self-emission floor, tinted by the material's own base colour.
     *  It lifts the darkest, light-starved recesses off pure black with the surface's hue (and bounces via
     *  multi-bounce, so it stays smooth rather than a flat flood). Magnitude is the brightest channel of the
     *  floor, so 0.05 = a ~5% colour glow regardless of how dark the material is. 0 = off. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|Editor DXR|Lighting", meta=(DisplayName="Colour Self-Emission (Floor)", ClampMin="0.0", ClampMax="1.0", UIMin="0.0", UIMax="0.25", EditCondition="BakeBackend==EMBGIDDGIBakeBackend::EditorDxrRayTracing", EditConditionHides))
    float DxrColorSelfEmission = 0.05f;

    /** Editor DXR: relocate probes off nearby geometry (and deactivate buried ones) so they distribute around
     *  the actual surfaces instead of ending up inside walls/columns/ceilings. Phase 4 - work in progress. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|Editor DXR|Probes", meta=(DisplayName="Probe Relocation", EditCondition="BakeBackend==EMBGIDDGIBakeBackend::EditorDxrRayTracing", EditConditionHides))
    bool bDxrProbeRelocation = false;

    /** Editor DXR: a probe with a surface closer than this is pushed away from it, by at most this distance. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|Editor DXR|Probes", meta=(DisplayName="Probe Relocation Distance (cm)", ClampMin="1.0", UIMin="5.0", UIMax="200.0", EditCondition="BakeBackend==EMBGIDDGIBakeBackend::EditorDxrRayTracing && bDxrProbeRelocation", EditConditionHides))
    float DxrProbeRelocationDistanceCm = 50.0f;

    /** SceneCaptureCube face resolution for Editor Probe Cube Capture RGBA. Kept deliberately small because this path bakes many probes and reads six faces per probe. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|Probe Cube Capture", meta=(ClampMin="4", ClampMax="16", UIMin="4", UIMax="16", EditCondition="BakeBackend==EMBGIDDGIBakeBackend::EditorProbeCubeCaptureRGBA"))
    int32 ProbeCaptureCubeResolution = 8;


    /** Enables Path Tracing on the tick-sliced SceneCaptureCube backend. Each sample is captured on a separate editor tick so accumulation has time to converge and D3D12 descriptor heaps can retire between samples. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|Probe Cube Capture", meta=(EditCondition="BakeBackend==EMBGIDDGIBakeBackend::EditorProbeCubeCaptureRGBA"))
    bool bProbeCaptureUsePathTracing = true;

    /** Path-traced samples per probe. When PathTracing is enabled, exactly one sample/capture is issued per editor tick and readback happens after this count. Raster capture still uses one sample. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|Probe Cube Capture", meta=(ClampMin="1", ClampMax="64", UIMin="1", UIMax="16", EditCondition="BakeBackend==EMBGIDDGIBakeBackend::EditorProbeCubeCaptureRGBA"))
    int32 ProbeCaptureSamplesPerProbe = 8;

    /** Disables post processing for probe capture so eye adaptation/auto exposure does not bake viewer-dependent brightening/darkening into GI. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|Probe Cube Capture", meta=(EditCondition="BakeBackend==EMBGIDDGIBakeBackend::EditorProbeCubeCaptureRGBA"))
    bool bProbeCaptureDisablePostProcessing = true;

    /** Exclude SkeletalMeshComponents from the SceneCaptureCube probe bake. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|Probe Cube Capture", meta=(EditCondition="BakeBackend==EMBGIDDGIBakeBackend::EditorProbeCubeCaptureRGBA"))
    bool bProbeCaptureExcludeSkeletalMeshes = true;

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

    /** Debug only: export tonemapped 8-bit JPG contact sheets of captured probe cubemaps under Saved/MovableBakedGI/ProbeCaptureDebug. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|Probe Cube Capture|Debug", meta=(EditCondition="BakeBackend==EMBGIDDGIBakeBackend::EditorProbeCubeCaptureRGBA"))
    bool bExportProbeCaptureDebugJPG = true;

    /** Maximum number of probe capture JPG previews written per bake. 0 means unlimited/all matching probes. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|Probe Cube Capture|Debug", meta=(ClampMin="0", ClampMax="1000000", UIMin="0", UIMax="1024", EditCondition="BakeBackend==EMBGIDDGIBakeBackend::EditorProbeCubeCaptureRGBA && bExportProbeCaptureDebugJPG"))
    int32 ProbeCaptureDebugJPGMaxCount = 0;

    /** Export every Nth linear probe index until ProbeCaptureDebugJPGMaxCount has been reached. 1 exports every probe. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|Probe Cube Capture|Debug", meta=(ClampMin="1", ClampMax="1024", UIMin="1", UIMax="64", EditCondition="BakeBackend==EMBGIDDGIBakeBackend::EditorProbeCubeCaptureRGBA && bExportProbeCaptureDebugJPG"))
    int32 ProbeCaptureDebugJPGEveryNthProbe = 1;

    /** Multiplier applied before Reinhard tonemapping for the 8-bit JPG preview only. Does not affect baked DDGI data. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|Probe Cube Capture|Debug", meta=(ClampMin="0.01", ClampMax="64.0", UIMin="0.1", UIMax="8.0", EditCondition="BakeBackend==EMBGIDDGIBakeBackend::EditorProbeCubeCaptureRGBA && bExportProbeCaptureDebugJPG"))
    float ProbeCaptureDebugJPGExposure = 1.0f;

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

    /** Compress the baked probe atlases to GPU block formats (irradiance -> BC6H, distance -> BC7) to cut asset
     *  file size and VRAM ~8x. Opt-in: re-bake to apply, and the runtime auto-detects the stored format. The
     *  distance atlas is precision-sensitive - if you see light leaks at probe boundaries with this on, turn it
     *  off and re-bake. Backend-agnostic (applies to whatever atlas the bake produced). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|Compression", meta=(DisplayName="Compress Atlases (BC6H / BC7)"))
    bool bCompressAtlases = false;

    // Analytic environment/lighting model for the CPU Reference bake only. The Editor DXR path does not
    // read these (it uses internal scaffolding defaults now, and real scene SkyLight + material albedo
    // later), so they are hidden from the UI unless the CPU Reference backend is selected.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|CPU Reference", meta=(EditCondition="BakeBackend==EMBGIDDGIBakeBackend::CpuSceneTrace", EditConditionHides))
    FLinearColor SkyColor = FLinearColor(0.34f, 0.46f, 0.72f, 1.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|CPU Reference", meta=(EditCondition="BakeBackend==EMBGIDDGIBakeBackend::CpuSceneTrace", EditConditionHides))
    FLinearColor GroundColor = FLinearColor(0.78f, 0.66f, 0.50f, 1.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|CPU Reference", meta=(ClampMin="0.0", UIMin="0.0", UIMax="4.0", EditCondition="BakeBackend==EMBGIDDGIBakeBackend::CpuSceneTrace", EditConditionHides))
    float EnvironmentIntensity = 0.35f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|CPU Reference", meta=(EditCondition="BakeBackend==EMBGIDDGIBakeBackend::CpuSceneTrace", EditConditionHides))
    FLinearColor FallbackAlbedo = FLinearColor(0.8f, 0.8f, 0.8f, 1.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|CPU Reference", meta=(ClampMin="0.0", UIMin="0.0", UIMax="8.0", EditCondition="BakeBackend==EMBGIDDGIBakeBackend::CpuSceneTrace", EditConditionHides))
    float DirectLightIntensityScale = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|CPU Reference", meta=(EditCondition="BakeBackend==EMBGIDDGIBakeBackend::CpuSceneTrace", EditConditionHides))
    bool bUseDirectionalLights = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake|CPU Reference", meta=(EditCondition="BakeBackend==EMBGIDDGIBakeBackend::CpuSceneTrace", EditConditionHides))
    bool bTraceDirectionalLightShadows = true;

    UFUNCTION(BlueprintCallable, Category="Static DDGI|Bake")
    int64 ComputeSettingsHash() const;
};
