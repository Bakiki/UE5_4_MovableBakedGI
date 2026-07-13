#include "MovableBakedGIRenderer.h"

#include "MBGIStaticDDGIAsset.h"

#include "CommonRenderResources.h"
#include "DataDrivenShaderPlatformInfo.h"
#include "FXRenderingUtils.h"
#include "GlobalShader.h"
#include "HAL/IConsoleManager.h"
#include "PipelineStateCache.h"
#include "PixelShaderUtils.h"
#include "PostProcess/PostProcessInputs.h"
#include "RenderGraphBuilder.h"
#include "RHICommandList.h"
#include "RHIStaticStates.h"
#include "SceneTexturesConfig.h"
#include "SceneView.h"
#include "ShaderParameterStruct.h"
#include "Stats/Stats.h"

DEFINE_LOG_CATEGORY_STATIC(LogMovableBakedGIRenderer, Log, All);

DECLARE_STATS_GROUP(TEXT("MovableBakedGI"), STATGROUP_MovableBakedGI, STATCAT_Advanced);
DECLARE_CYCLE_STAT(TEXT("PrePostProcess Composite"), STAT_MovableBakedGI_RenderDiffuseIndirectLight, STATGROUP_MovableBakedGI);
DECLARE_CYCLE_STAT(TEXT("Apply Pass Setup"), STAT_MovableBakedGI_ApplyPassSetup, STATGROUP_MovableBakedGI);
DECLARE_CYCLE_STAT(TEXT("Upload Atlas"), STAT_MovableBakedGI_UploadAtlas, STATGROUP_MovableBakedGI);
DECLARE_DWORD_COUNTER_STAT(TEXT("Uploaded Volume States"), STAT_MovableBakedGI_UploadedVolumeStates, STATGROUP_MovableBakedGI);
DECLARE_DWORD_COUNTER_STAT(TEXT("Rendered Views"), STAT_MovableBakedGI_RenderedViews, STATGROUP_MovableBakedGI);
DECLARE_DWORD_COUNTER_STAT(TEXT("Skipped Views"), STAT_MovableBakedGI_SkippedViews, STATGROUP_MovableBakedGI);

static TAutoConsoleVariable<int32> CVarMBGIEnable(
    TEXT("r.MovableBakedGI.Enable"),
    1,
    TEXT("Enables the Static DDGI plugin renderer. 0=off, 1=on."),
    ECVF_RenderThreadSafe);

static TAutoConsoleVariable<float> CVarMBGIGlobalStrength(
    TEXT("r.MovableBakedGI.GlobalStrength"),
    1.0f,
    TEXT("Global multiplier for Static DDGI. Use per-volume Intensity first."),
    ECVF_RenderThreadSafe);


static TAutoConsoleVariable<int32> CVarMBGIDebug(
    TEXT("r.MovableBakedGI.Debug"),
    0,
    TEXT("Static DDGI debug view. 0=normal, 1=GI only, 2=volume mask, 3=local UVW, 4=base color, 5=raw irradiance, 6=blend alpha, 7=probe cell index, 8=visibility weight, 9=SVE alive, 10=uploaded state, 11=required resources, 16=sky visibility, 17=sky fill."),
    ECVF_RenderThreadSafe);

static TAutoConsoleVariable<int32> CVarMBGIDebugLog(
    TEXT("r.MovableBakedGI.DebugLog"),
    0,
    TEXT("Logs Static DDGI render-state activity."),
    ECVF_RenderThreadSafe);

static TAutoConsoleVariable<int32> CVarMBGIVisibility(
    TEXT("r.MovableBakedGI.Visibility"),
    1,
    TEXT("Enables DDGI distance/visibility weighting. 0=irradiance only for diagnosis, 1=normal visibility weighting."),
    ECVF_RenderThreadSafe);

static TAutoConsoleVariable<int32> CVarMBGIProfileLog(
    TEXT("r.MovableBakedGI.ProfileLog"),
    0,
    TEXT("Logs lightweight runtime profiling breadcrumbs every 120 rendered/skipped views. GPU timing is measured via ProfileGPU/RDG event MovableBakedGI.Apply."),
    ECVF_RenderThreadSafe);

// Probe visualization (GPU impostor spheres in the SVE; see AddMBGIProbeDebugPass, which mirrors UE's
// Volumetric Lightmap visualizer). These tuning cvars moved here from the component module when the legacy
// CPU scene proxy was removed - the GPU pass is now the only probe drawer.
static TAutoConsoleVariable<int32> CVarMBGIDebugProbes(
    TEXT("r.MovableBakedGI.DebugProbes"),
    0,
    TEXT("Viewport debug for MBGI probes. 0=off, 1=irradiance spheres, 2=hit-ratio spheres, 3=mean-distance spheres."),
    ECVF_RenderThreadSafe);

static TAutoConsoleVariable<float> CVarMBGIDebugProbeSize(
    TEXT("r.MovableBakedGI.DebugProbeSize"),
    14.0f,
    TEXT("Viewport debug probe sphere radius in centimeters."),
    ECVF_RenderThreadSafe);

static TAutoConsoleVariable<int32> CVarMBGIDebugProbeMaxCount(
    TEXT("r.MovableBakedGI.DebugProbeMaxCount"),
    512,
    TEXT("Maximum number of probe spheres drawn. 0 = unlimited (can be slow for very large volumes)."),
    ECVF_RenderThreadSafe);

static TAutoConsoleVariable<int32> CVarMBGIDebugProbeStride(
    TEXT("r.MovableBakedGI.DebugProbeStride"),
    1,
    TEXT("Draw every Nth debug probe. 1 draws every probe."),
    ECVF_RenderThreadSafe);

static TAutoConsoleVariable<float> CVarMBGIDebugProbeMaxDrawDistance(
    TEXT("r.MovableBakedGI.DebugProbeMaxDrawDistance"),
    5000.0f,
    TEXT("Max distance (cm) from the view origin for drawing debug probes. 0 disables distance culling."),
    ECVF_RenderThreadSafe);

static TAutoConsoleVariable<float> CVarMBGIDebugProbeExposure(
    TEXT("r.MovableBakedGI.DebugProbeExposure"),
    0.08f,
    TEXT("Display exposure multiplier for irradiance debug probes. Lower prevents HDR irradiance clipping to white."),
    ECVF_RenderThreadSafe);

static TAutoConsoleVariable<int32> CVarMBGIDebugProbeToneMap(
    TEXT("r.MovableBakedGI.DebugProbeToneMap"),
    1,
    TEXT("Apply Reinhard tonemapping to irradiance debug probe colors."),
    ECVF_RenderThreadSafe);

// Depth-occlude the GPU debug probes against scene geometry. 0 (default) = draw on top (x-ray, always
// visible); 1 = probes are hidden behind geometry (binds scene depth read-only).
static TAutoConsoleVariable<int32> CVarMBGIDebugProbeDepthTest(
    TEXT("r.MovableBakedGI.DebugProbeDepthTest"),
    0,
    TEXT("GPU debug probes: 0=draw on top (default), 1=occluded by scene geometry (depth-tested)."),
    ECVF_RenderThreadSafe);

namespace MBGIStaticDDGIRenderer
{
    static TMap<uint32, FMBGIStaticDDGIRenderState> GVolumeStates;
    static uint32 GRenderSkipLogCounter = 0;

    static void DebugLogSkip_RenderThread(const TCHAR* Reason)
    {
        INC_DWORD_STAT(STAT_MovableBakedGI_SkippedViews);

        const bool bDebugLog = CVarMBGIDebugLog.GetValueOnRenderThread() != 0;
        const bool bProfileLog = CVarMBGIProfileLog.GetValueOnRenderThread() != 0;
        if (!bDebugLog && !bProfileLog)
        {
            return;
        }

        // Avoid flooding the log while still making a missing render path obvious.
        if ((GRenderSkipLogCounter++ % 120u) == 0u)
        {
            UE_LOG(LogMovableBakedGIRenderer, Warning, TEXT("Static DDGI skipped: %s"), Reason);
        }
    }

    static FTextureRHIRef CreateAndUploadAtlas_RenderThread(
        FRHICommandListImmediate& RHICmdList,
        const TCHAR* DebugName,
        const FIntPoint Size,
        const TArray<uint8>& Data)
    {
        SCOPE_CYCLE_COUNTER(STAT_MovableBakedGI_UploadAtlas);
        if (Size.X <= 0 || Size.Y <= 0 || Data.Num() != Size.X * Size.Y * MBGI_RGBA16F_BYTES_PER_TEXEL)
        {
            return nullptr;
        }

        FRHITextureCreateDesc Desc = FRHITextureCreateDesc::Create2D(DebugName, Size.X, Size.Y, PF_FloatRGBA)
            .SetNumMips(1)
            .SetFlags(ETextureCreateFlags::ShaderResource);

        FTextureRHIRef Texture = RHICreateTexture(Desc);
        if (!Texture.IsValid())
        {
            if (CVarMBGIDebugLog.GetValueOnRenderThread() != 0)
            {
                UE_LOG(LogMovableBakedGIRenderer, Warning, TEXT("Static DDGI failed to create atlas texture %s %dx%d."), DebugName, Size.X, Size.Y);
            }
            return nullptr;
        }

        const uint32 SourceStride = static_cast<uint32>(Size.X * MBGI_RGBA16F_BYTES_PER_TEXEL);
        const FUpdateTextureRegion2D Region(0, 0, 0, 0, static_cast<uint32>(Size.X), static_cast<uint32>(Size.Y));
        RHICmdList.UpdateTexture2D(Texture, 0, Region, SourceStride, Data.GetData());
        return Texture;
    }

    static const FMBGIStaticDDGIRenderState* FindBestStateForView_RenderThread(const FSceneView& View)
    {
        const FSceneInterface* ViewScene = (View.Family != nullptr) ? View.Family->Scene : nullptr;
        if (!ViewScene)
        {
            return nullptr;
        }

        const FMBGIStaticDDGIRenderState* BestState = nullptr;
        int32 BestPriority = TNumericLimits<int32>::Min();

        for (const TPair<uint32, FMBGIStaticDDGIRenderState>& Pair : GVolumeStates)
        {
            const FMBGIStaticDDGIRenderState& State = Pair.Value;
            if (State.SourceScene != ViewScene || !State.IrradianceA.IsValid() || !State.DistanceA.IsValid())
            {
                continue;
            }

            if (!BestState || State.Priority > BestPriority)
            {
                BestState = &State;
                BestPriority = State.Priority;
            }
        }

        return BestState;
    }
}


class FMovableBakedGIDiagnosticPS final : public FGlobalShader
{
public:
    DECLARE_GLOBAL_SHADER(FMovableBakedGIDiagnosticPS);
    SHADER_USE_PARAMETER_STRUCT(FMovableBakedGIDiagnosticPS, FGlobalShader);

    BEGIN_SHADER_PARAMETER_STRUCT(FParameters, )
        SHADER_PARAMETER(FVector4f, MBGI_DiagnosticColor)
        RENDER_TARGET_BINDING_SLOTS()
    END_SHADER_PARAMETER_STRUCT()

    static bool ShouldCompilePermutation(const FGlobalShaderPermutationParameters& Parameters)
    {
        return IsFeatureLevelSupported(Parameters.Platform, ERHIFeatureLevel::SM5);
    }
};

IMPLEMENT_GLOBAL_SHADER(
    FMovableBakedGIDiagnosticPS,
    "/Plugin/MovableBakedGI/MovableBakedGIPlugin.usf",
    "MovableBakedGIDiagnosticPS",
    SF_Pixel);

static void AddMBGIDiagnosticPass(
    FRDGBuilder& GraphBuilder,
    const FSceneView& View,
    const FIntRect& ViewRect,
    FRDGTextureRef SceneColor,
    const FVector4f& Color,
    const TCHAR* EventName)
{
    (void)EventName;
    if (!SceneColor || ViewRect.IsEmpty())
    {
        return;
    }

    FMovableBakedGIDiagnosticPS::FParameters* Parameters = GraphBuilder.AllocParameters<FMovableBakedGIDiagnosticPS::FParameters>();
    Parameters->MBGI_DiagnosticColor = Color;
    Parameters->RenderTargets[0] = FRenderTargetBinding(SceneColor, ERenderTargetLoadAction::ENoAction);

    const FGlobalShaderMap* ShaderMap = GetGlobalShaderMap(View.GetFeatureLevel());
    const TShaderMapRef<FMovableBakedGIDiagnosticPS> PixelShader(ShaderMap);
    FPixelShaderUtils::AddFullscreenPass(
        GraphBuilder,
        ShaderMap,
        RDG_EVENT_NAME("Static DDGI Diagnostic"),
        PixelShader,
        Parameters,
        ViewRect,
        TStaticBlendState<>::GetRHI(),
        TStaticRasterizerState<>::GetRHI(),
        TStaticDepthStencilState<false, CF_Always>::GetRHI());
}

class FMovableBakedGIPluginPS final : public FGlobalShader
{
public:
    DECLARE_GLOBAL_SHADER(FMovableBakedGIPluginPS);
    SHADER_USE_PARAMETER_STRUCT(FMovableBakedGIPluginPS, FGlobalShader);

    BEGIN_SHADER_PARAMETER_STRUCT(FParameters, )
        SHADER_PARAMETER_RDG_TEXTURE(Texture2D, MBGI_SceneDepthZ)
        SHADER_PARAMETER_RDG_TEXTURE(Texture2D, MBGI_GBufferA)
        SHADER_PARAMETER_RDG_TEXTURE(Texture2D, MBGI_GBufferC)
        SHADER_PARAMETER_SAMPLER(SamplerState, MBGI_PointSampler)

        SHADER_PARAMETER_TEXTURE(Texture2D, MBGI_IrradianceA)
        SHADER_PARAMETER_TEXTURE(Texture2D, MBGI_DistanceA)
        SHADER_PARAMETER_TEXTURE(Texture2D, MBGI_IrradianceB)
        SHADER_PARAMETER_TEXTURE(Texture2D, MBGI_DistanceB)
        SHADER_PARAMETER_TEXTURE(Texture2D, MBGI_ProbeOffsetTexture)
        SHADER_PARAMETER(int32, MBGI_HasProbeOffsets)
        SHADER_PARAMETER_SAMPLER(SamplerState, MBGI_AtlasSampler)

        SHADER_PARAMETER(FVector4f, MBGI_Params)
        SHADER_PARAMETER(FVector4f, MBGI_BlendParams)
        SHADER_PARAMETER(FVector4f, MBGI_SkyLightParams)
        SHADER_PARAMETER(float, MBGI_SkyExcludeFromBox)
        SHADER_PARAMETER_TEXTURE(Texture2D, MBGI_RuntimeSkyTexture)
        SHADER_PARAMETER_SAMPLER(SamplerState, MBGI_RuntimeSkySampler)
        SHADER_PARAMETER(int32, MBGI_HasRuntimeSky)
        SHADER_PARAMETER(FVector4f, MBGI_ProbeCountsAndMaxDistance)
        SHADER_PARAMETER(FVector4f, MBGI_IrradianceAtlasInfo)
        SHADER_PARAMETER(FVector4f, MBGI_DistanceAtlasInfo)
        SHADER_PARAMETER(FVector4f, MBGI_ViewRectMinAndInvSize)
        SHADER_PARAMETER(FVector4f, MBGI_WorldToVolumeRow0)
        SHADER_PARAMETER(FVector4f, MBGI_WorldToVolumeRow1)
        SHADER_PARAMETER(FVector4f, MBGI_WorldToVolumeRow2)
        SHADER_PARAMETER(FMatrix44f, MBGI_ClipToWorld)

        RENDER_TARGET_BINDING_SLOTS()
    END_SHADER_PARAMETER_STRUCT()

    static bool ShouldCompilePermutation(const FGlobalShaderPermutationParameters& Parameters)
    {
        return IsFeatureLevelSupported(Parameters.Platform, ERHIFeatureLevel::SM5);
    }
};

IMPLEMENT_GLOBAL_SHADER(
    FMovableBakedGIPluginPS,
    "/Plugin/MovableBakedGI/MovableBakedGIPlugin.usf",
    "MovableBakedGIPluginPS",
    SF_Pixel);

// ---------------------------------------------------------------------------------------------------
// Debug-probe visualization (GPU impostor spheres).
//
// One camera-facing billboard per probe is synthesized in the vertex shader from SV_VertexID/
// SV_InstanceID (no vertex or index buffer); the pixel shader ray-sphere intersects it and shades the
// hit from the octahedral irradiance atlas. This mirrors the engine's VisualizeVolumetricLightmap
// technique and costs ~zero CPU per frame - unlike the old scene proxy that rebuilt tessellated spheres
// every frame. View data is fed from the CPU as loose params (no View UB), matching the composite pass.
// ---------------------------------------------------------------------------------------------------
BEGIN_SHADER_PARAMETER_STRUCT(FMBGIProbeDebugCommonParameters, )
    SHADER_PARAMETER(FMatrix44f, MBGIDbg_WorldToClip)
    SHADER_PARAMETER(FVector4f, MBGIDbg_CameraAndProjScaleX)
    SHADER_PARAMETER(FVector4f, MBGIDbg_ViewRight)
    SHADER_PARAMETER(FVector4f, MBGIDbg_ViewUp)
    SHADER_PARAMETER(FVector4f, MBGIDbg_GridWorldOrigin)
    SHADER_PARAMETER(FVector4f, MBGIDbg_GridWorldAxisX)
    SHADER_PARAMETER(FVector4f, MBGIDbg_GridWorldAxisY)
    SHADER_PARAMETER(FVector4f, MBGIDbg_GridWorldAxisZ)
    SHADER_PARAMETER(FVector4f, MBGIDbg_ProbeCounts)
    SHADER_PARAMETER(FVector4f, MBGIDbg_DrawParams)
    SHADER_PARAMETER(FVector4f, MBGIDbg_DisplayParams)
    SHADER_PARAMETER_TEXTURE(Texture2D, MBGIDbg_ProbeOffsetTexture)
    SHADER_PARAMETER(int32, MBGIDbg_HasProbeOffsets)
    SHADER_PARAMETER_TEXTURE(Texture2D, MBGIDbg_IrradianceAtlas)
    SHADER_PARAMETER(FVector4f, MBGIDbg_IrradianceAtlasInfo)
    SHADER_PARAMETER_TEXTURE(Texture2D, MBGIDbg_DistanceAtlas)
    SHADER_PARAMETER(FVector4f, MBGIDbg_DistanceAtlasInfo)
    SHADER_PARAMETER_SAMPLER(SamplerState, MBGIDbg_AtlasSampler)
    SHADER_PARAMETER(FVector4f, MBGIDbg_WorldToVolumeRow0)
    SHADER_PARAMETER(FVector4f, MBGIDbg_WorldToVolumeRow1)
    SHADER_PARAMETER(FVector4f, MBGIDbg_WorldToVolumeRow2)
END_SHADER_PARAMETER_STRUCT()

class FMBGIProbeDebugVS final : public FGlobalShader
{
public:
    DECLARE_GLOBAL_SHADER(FMBGIProbeDebugVS);
    SHADER_USE_PARAMETER_STRUCT(FMBGIProbeDebugVS, FGlobalShader);
    using FParameters = FMBGIProbeDebugCommonParameters;

    static bool ShouldCompilePermutation(const FGlobalShaderPermutationParameters& Parameters)
    {
        return IsFeatureLevelSupported(Parameters.Platform, ERHIFeatureLevel::SM5);
    }
};

IMPLEMENT_GLOBAL_SHADER(
    FMBGIProbeDebugVS,
    "/Plugin/MovableBakedGI/MovableBakedGIProbeDebug.usf",
    "MovableBakedGIProbeDebugVS",
    SF_Vertex);

class FMBGIProbeDebugPS final : public FGlobalShader
{
public:
    DECLARE_GLOBAL_SHADER(FMBGIProbeDebugPS);
    SHADER_USE_PARAMETER_STRUCT(FMBGIProbeDebugPS, FGlobalShader);

    BEGIN_SHADER_PARAMETER_STRUCT(FParameters, )
        SHADER_PARAMETER_STRUCT_INCLUDE(FMBGIProbeDebugCommonParameters, Common)
        RENDER_TARGET_BINDING_SLOTS()
    END_SHADER_PARAMETER_STRUCT()

    static bool ShouldCompilePermutation(const FGlobalShaderPermutationParameters& Parameters)
    {
        return IsFeatureLevelSupported(Parameters.Platform, ERHIFeatureLevel::SM5);
    }
};

IMPLEMENT_GLOBAL_SHADER(
    FMBGIProbeDebugPS,
    "/Plugin/MovableBakedGI/MovableBakedGIProbeDebug.usf",
    "MovableBakedGIProbeDebugPS",
    SF_Pixel);

static void AddMBGIProbeDebugPass(
    FRDGBuilder& GraphBuilder,
    const FSceneView& View,
    const FIntRect& ViewRect,
    FRDGTextureRef SceneColor,
    FRDGTextureRef SceneDepth,
    const FMBGIStaticDDGIRenderState& State,
    int32 DebugMode,
    float RadiusCm,
    int32 Stride,
    int32 MaxCount,
    float MaxDrawDistanceCm,
    float Exposure,
    bool bToneMap,
    bool bDepthTest)
{
    if (!SceneColor || ViewRect.IsEmpty() || !State.IrradianceA.IsValid())
    {
        return;
    }

    const int32 TotalProbes =
        FMath::Max(1, State.ProbeCounts.X) *
        FMath::Max(1, State.ProbeCounts.Y) *
        FMath::Max(1, State.ProbeCounts.Z);

    Stride = FMath::Max(1, Stride);
    int32 NumInstances = FMath::DivideAndRoundUp(TotalProbes, Stride);
    if (MaxCount > 0)
    {
        NumInstances = FMath::Min(NumInstances, MaxCount);
    }
    if (NumInstances <= 0)
    {
        return;
    }

    FMBGIProbeDebugPS::FParameters* PassParameters = GraphBuilder.AllocParameters<FMBGIProbeDebugPS::FParameters>();
    FMBGIProbeDebugCommonParameters& Common = PassParameters->Common;

    Common.MBGIDbg_WorldToClip = FMatrix44f(View.ViewMatrices.GetViewProjectionMatrix());
    const FVector CameraOrigin = View.ViewMatrices.GetViewOrigin();
    const float ProjScaleX = static_cast<float>(View.ViewMatrices.GetProjectionMatrix().M[0][0]);
    Common.MBGIDbg_CameraAndProjScaleX = FVector4f(
        static_cast<float>(CameraOrigin.X),
        static_cast<float>(CameraOrigin.Y),
        static_cast<float>(CameraOrigin.Z),
        ProjScaleX);
    const FVector CameraRight = View.GetViewRight();
    const FVector CameraUp = View.GetViewUp();
    Common.MBGIDbg_ViewRight = FVector4f(static_cast<float>(CameraRight.X), static_cast<float>(CameraRight.Y), static_cast<float>(CameraRight.Z), 0.0f);
    Common.MBGIDbg_ViewUp = FVector4f(static_cast<float>(CameraUp.X), static_cast<float>(CameraUp.Y), static_cast<float>(CameraUp.Z), 0.0f);

    Common.MBGIDbg_GridWorldOrigin = State.ProbeGridWorldOrigin;
    Common.MBGIDbg_GridWorldAxisX = State.ProbeGridWorldAxisX;
    Common.MBGIDbg_GridWorldAxisY = State.ProbeGridWorldAxisY;
    Common.MBGIDbg_GridWorldAxisZ = State.ProbeGridWorldAxisZ;
    Common.MBGIDbg_ProbeCounts = FVector4f(
        static_cast<float>(FMath::Max(1, State.ProbeCounts.X)),
        static_cast<float>(FMath::Max(1, State.ProbeCounts.Y)),
        static_cast<float>(FMath::Max(1, State.ProbeCounts.Z)),
        static_cast<float>(TotalProbes));
    Common.MBGIDbg_DrawParams = FVector4f(
        FMath::Max(0.1f, RadiusCm),
        static_cast<float>(Stride),
        FMath::Max(0.0f, MaxDrawDistanceCm),
        static_cast<float>(DebugMode));
    Common.MBGIDbg_DisplayParams = FVector4f(
        FMath::Max(0.0f, Exposure),
        bToneMap ? 1.0f : 0.0f,
        1.0f, // PreExposure lives in the View UB (not bound here); brightness is tuned via DebugProbeExposure
        0.002f);

    const bool bHasOffsets = State.ProbeOffsetTexture.IsValid();
    Common.MBGIDbg_ProbeOffsetTexture = bHasOffsets ? State.ProbeOffsetTexture : State.IrradianceA;
    Common.MBGIDbg_HasProbeOffsets = bHasOffsets ? 1 : 0;

    Common.MBGIDbg_IrradianceAtlas = State.IrradianceA;
    Common.MBGIDbg_IrradianceAtlasInfo = FVector4f(
        static_cast<float>(FMath::Max(1, State.IrradianceAtlasSize.X)),
        static_cast<float>(FMath::Max(1, State.IrradianceAtlasSize.Y)),
        static_cast<float>(FMath::Max(1, State.IrradianceOctSize + 2)),
        static_cast<float>(FMath::Max(1, State.IrradianceOctSize)));
    Common.MBGIDbg_DistanceAtlas = State.DistanceA.IsValid() ? State.DistanceA : State.IrradianceA;
    Common.MBGIDbg_DistanceAtlasInfo = FVector4f(
        static_cast<float>(FMath::Max(1, State.DistanceAtlasSize.X)),
        static_cast<float>(FMath::Max(1, State.DistanceAtlasSize.Y)),
        static_cast<float>(FMath::Max(1, State.DistanceOctSize + 2)),
        static_cast<float>(FMath::Max(1, State.DistanceOctSize)));
    Common.MBGIDbg_AtlasSampler = TStaticSamplerState<SF_Bilinear, AM_Clamp, AM_Clamp, AM_Clamp>::GetRHI();

    Common.MBGIDbg_WorldToVolumeRow0 = State.WorldToVolumeRow0;
    Common.MBGIDbg_WorldToVolumeRow1 = State.WorldToVolumeRow1;
    Common.MBGIDbg_WorldToVolumeRow2 = State.WorldToVolumeRow2;

    PassParameters->RenderTargets[0] = FRenderTargetBinding(SceneColor, ERenderTargetLoadAction::ELoad);
    const bool bTestDepth = bDepthTest && (SceneDepth != nullptr);
    if (bTestDepth)
    {
        // Test against scene depth (geometry occludes probes) but do NOT write depth, so this debug
        // overlay never disturbs scene depth that later post-process passes might sample. Off by default
        // (draws on top like the old proxy) to avoid depth-target binding assumptions on all render paths.
        PassParameters->RenderTargets.DepthStencil = FDepthStencilBinding(
            SceneDepth,
            ERenderTargetLoadAction::ELoad,
            ERenderTargetLoadAction::ENoAction,
            FExclusiveDepthStencil::DepthRead_StencilNop);
    }

    const FGlobalShaderMap* ShaderMap = GetGlobalShaderMap(View.GetFeatureLevel());
    TShaderMapRef<FMBGIProbeDebugVS> VertexShader(ShaderMap);
    TShaderMapRef<FMBGIProbeDebugPS> PixelShader(ShaderMap);

    GraphBuilder.AddPass(
        RDG_EVENT_NAME("MovableBakedGI.ProbeDebug %d probes", NumInstances),
        PassParameters,
        ERDGPassFlags::Raster,
        [VertexShader, PixelShader, PassParameters, ViewRect, NumInstances, bTestDepth](FRHICommandList& RHICmdList)
        {
            FGraphicsPipelineStateInitializer PSOInit;
            RHICmdList.ApplyCachedRenderTargets(PSOInit);
            RHICmdList.SetViewport(ViewRect.Min.X, ViewRect.Min.Y, 0.0f, ViewRect.Max.X, ViewRect.Max.Y, 1.0f);

            PSOInit.RasterizerState = TStaticRasterizerState<FM_Solid, CM_None>::GetRHI();
            PSOInit.DepthStencilState = bTestDepth
                ? TStaticDepthStencilState<false, CF_DepthNearOrEqual>::GetRHI()
                : TStaticDepthStencilState<false, CF_Always>::GetRHI();
            PSOInit.BlendState = TStaticBlendState<CW_RGB>::GetRHI();
            PSOInit.PrimitiveType = PT_TriangleList;
            PSOInit.BoundShaderState.VertexDeclarationRHI = GEmptyVertexDeclaration.VertexDeclarationRHI;
            PSOInit.BoundShaderState.VertexShaderRHI = VertexShader.GetVertexShader();
            PSOInit.BoundShaderState.PixelShaderRHI = PixelShader.GetPixelShader();

            SetGraphicsPipelineState(RHICmdList, PSOInit, 0);
            SetShaderParameters(RHICmdList, VertexShader, VertexShader.GetVertexShader(), PassParameters->Common);
            SetShaderParameters(RHICmdList, PixelShader, PixelShader.GetPixelShader(), *PassParameters);

            RHICmdList.SetStreamSource(0, nullptr, 0);
            RHICmdList.DrawPrimitive(0, 2, static_cast<uint32>(NumInstances));
        });
}

FMovableBakedGIRenderer::FMovableBakedGIRenderer() = default;

FMovableBakedGIRenderer::~FMovableBakedGIRenderer()
{
    Deinitialize();
}

void FMovableBakedGIRenderer::Initialize()
{
    if (!SceneViewExtension.IsValid())
    {
        SceneViewExtension = FSceneViewExtensions::NewExtension<FMovableBakedGISceneViewExtension>();
        UE_LOG(LogMovableBakedGIRenderer, Log, TEXT("Static DDGI registered SceneViewExtension (PrePostProcessPass composite; no Renderer/Private, binary-engine compatible)."));
    }
}

void FMovableBakedGIRenderer::Deinitialize()
{
    // Dropping our shared ref deregisters the extension from the global registry; frames already
    // gathered on the render thread keep their own ref alive until they finish.
    SceneViewExtension.Reset();

    ENQUEUE_RENDER_COMMAND(MBGI_ClearStaticDDGIStates)(
        [](FRHICommandListImmediate& RHICmdList)
        {
            FMovableBakedGIRenderer::ClearVolumeStates_RenderThread();
        });
}

void FMovableBakedGIRenderer::SetVolumeState_RenderThread(const FMBGIStaticDDGIRenderState& State, TSharedPtr<FMBGIStaticDDGIUploadPayload, ESPMode::ThreadSafe> UploadPayload)
{
    check(IsInRenderingThread());

    if (State.VolumeId == 0 || !State.SourceScene)
    {
        return;
    }

    FMBGIStaticDDGIRenderState& StoredState = MBGIStaticDDGIRenderer::GVolumeStates.FindOrAdd(State.VolumeId);
    const bool bHadTextures = StoredState.IrradianceA.IsValid() && StoredState.DistanceA.IsValid();

    FTextureRHIRef ExistingIrradianceA = StoredState.IrradianceA;
    FTextureRHIRef ExistingDistanceA = StoredState.DistanceA;
    FTextureRHIRef ExistingIrradianceB = StoredState.IrradianceB;
    FTextureRHIRef ExistingDistanceB = StoredState.DistanceB;
    FTextureRHIRef ExistingProbeOffsetTexture = StoredState.ProbeOffsetTexture;

    StoredState = State;

    if (UploadPayload.IsValid())
    {
        FRHICommandListImmediate& RHICmdList = FRHICommandListExecutor::GetImmediateCommandList();
        StoredState.IrradianceA = MBGIStaticDDGIRenderer::CreateAndUploadAtlas_RenderThread(RHICmdList, TEXT("MBGI_IrradianceA"), UploadPayload->IrradianceAtlasSize, UploadPayload->IrradianceA);
        StoredState.DistanceA = MBGIStaticDDGIRenderer::CreateAndUploadAtlas_RenderThread(RHICmdList, TEXT("MBGI_DistanceA"), UploadPayload->DistanceAtlasSize, UploadPayload->DistanceA);

        // Per-probe relocation offsets uploaded as a probeCount x 1 RGBA16F row (null when relocation is off).
        StoredState.ProbeOffsetTexture = (UploadPayload->ProbeCount > 0 && UploadPayload->ProbeOffsetData.Num() == UploadPayload->ProbeCount * MBGI_RGBA16F_BYTES_PER_TEXEL)
            ? MBGIStaticDDGIRenderer::CreateAndUploadAtlas_RenderThread(RHICmdList, TEXT("MBGI_ProbeOffsets"), FIntPoint(UploadPayload->ProbeCount, 1), UploadPayload->ProbeOffsetData)
            : FTextureRHIRef();

        if (UploadPayload->IrradianceB.Num() == UploadPayload->IrradianceAtlasSize.X * UploadPayload->IrradianceAtlasSize.Y * MBGI_RGBA16F_BYTES_PER_TEXEL &&
            UploadPayload->DistanceB.Num() == UploadPayload->DistanceAtlasSize.X * UploadPayload->DistanceAtlasSize.Y * MBGI_RGBA16F_BYTES_PER_TEXEL)
        {
            StoredState.IrradianceB = MBGIStaticDDGIRenderer::CreateAndUploadAtlas_RenderThread(RHICmdList, TEXT("MBGI_IrradianceB"), UploadPayload->IrradianceAtlasSize, UploadPayload->IrradianceB);
            StoredState.DistanceB = MBGIStaticDDGIRenderer::CreateAndUploadAtlas_RenderThread(RHICmdList, TEXT("MBGI_DistanceB"), UploadPayload->DistanceAtlasSize, UploadPayload->DistanceB);
        }
        else
        {
            StoredState.IrradianceB.SafeRelease();
            StoredState.DistanceB.SafeRelease();
            StoredState.Params.W = 0.0f;
        }
    }
    else if (bHadTextures)
    {
        StoredState.IrradianceA = ExistingIrradianceA;
        StoredState.DistanceA = ExistingDistanceA;
        StoredState.IrradianceB = ExistingIrradianceB;
        StoredState.DistanceB = ExistingDistanceB;
        StoredState.ProbeOffsetTexture = ExistingProbeOffsetTexture;
    }

    if (!StoredState.IrradianceA.IsValid() || !StoredState.DistanceA.IsValid())
    {
        if (CVarMBGIDebugLog.GetValueOnRenderThread() != 0)
        {
            UE_LOG(LogMovableBakedGIRenderer, Warning, TEXT("Static DDGI upload failed for VolumeId=%u. IrradianceA=%d DistanceA=%d"),
                State.VolumeId,
                StoredState.IrradianceA.IsValid() ? 1 : 0,
                StoredState.DistanceA.IsValid() ? 1 : 0);
        }
        MBGIStaticDDGIRenderer::GVolumeStates.Remove(State.VolumeId);
        return;
    }

    if (!StoredState.IrradianceB.IsValid() || !StoredState.DistanceB.IsValid())
    {
        StoredState.Params.W = 0.0f;
    }

    SET_DWORD_STAT(STAT_MovableBakedGI_UploadedVolumeStates, MBGIStaticDDGIRenderer::GVolumeStates.Num());

    if (CVarMBGIDebugLog.GetValueOnRenderThread() != 0 || CVarMBGIProfileLog.GetValueOnRenderThread() != 0)
    {
        UE_LOG(LogMovableBakedGIRenderer, Log, TEXT("Static DDGI state updated. VolumeId=%u Upload=%d HadTextures=%d Hash=%u UploadedStates=%d"),
            State.VolumeId,
            UploadPayload.IsValid() ? 1 : 0,
            bHadTextures ? 1 : 0,
            State.RuntimeHash,
            MBGIStaticDDGIRenderer::GVolumeStates.Num());
    }
}

void FMovableBakedGIRenderer::RemoveVolumeState_RenderThread(uint32 VolumeId)
{
    check(IsInRenderingThread());
    MBGIStaticDDGIRenderer::GVolumeStates.Remove(VolumeId);
    SET_DWORD_STAT(STAT_MovableBakedGI_UploadedVolumeStates, MBGIStaticDDGIRenderer::GVolumeStates.Num());
}

void FMovableBakedGIRenderer::ClearVolumeStates_RenderThread()
{
    check(IsInRenderingThread());
    MBGIStaticDDGIRenderer::GVolumeStates.Reset();
    SET_DWORD_STAT(STAT_MovableBakedGI_UploadedVolumeStates, 0);
}

FMovableBakedGISceneViewExtension::FMovableBakedGISceneViewExtension(const FAutoRegister& AutoRegister)
    : FSceneViewExtensionBase(AutoRegister)
{
}

void FMovableBakedGISceneViewExtension::PrePostProcessPass_RenderThread(
    FRDGBuilder& GraphBuilder,
    const FSceneView& View,
    const FPostProcessingInputs& Inputs)
{
    SCOPE_CYCLE_COUNTER(STAT_MovableBakedGI_RenderDiffuseIndirectLight);

    const int32 DebugMode = CVarMBGIDebug.GetValueOnRenderThread();

    if (CVarMBGIEnable.GetValueOnRenderThread() == 0)
    {
        MBGIStaticDDGIRenderer::DebugLogSkip_RenderThread(TEXT("r.MovableBakedGI.Enable is 0"));
        return;
    }

    // Public/Internal scene textures: SceneColor (HDR, pre-tonemap), SceneDepth, GBufferA (normal),
    // GBufferC (base color). All come from the engine's scene-texture uniform buffer.
    if (!Inputs.SceneTextures)
    {
        MBGIStaticDDGIRenderer::DebugLogSkip_RenderThread(TEXT("no scene-texture uniform buffer at PrePostProcessPass"));
        return;
    }

    const FSceneTextureUniformParameters* SceneTextures = Inputs.SceneTextures->GetContents();
    if (!SceneTextures)
    {
        MBGIStaticDDGIRenderer::DebugLogSkip_RenderThread(TEXT("scene-texture uniform buffer has no contents"));
        return;
    }

    FRDGTextureRef SceneColor = SceneTextures->SceneColorTexture;
    FRDGTextureRef SceneDepthZ = SceneTextures->SceneDepthTexture;
    FRDGTextureRef GBufferA = SceneTextures->GBufferATexture;
    FRDGTextureRef GBufferC = SceneTextures->GBufferCTexture;

    // Render-space (internal, pre-upscale) view rectangle. FSceneView only exposes the output-space
    // UnscaledViewRect; this public helper returns the rect that matches SceneColor/GBuffer texels
    // and is correct per-eye for instanced-stereo VR.
    const FIntRect ViewRect = UE::FXRenderingUtils::GetRawViewRectUnsafe(View);

    // Debug 9 proves the SceneViewExtension composite path is alive. It intentionally does not
    // require an uploaded DDGI state, GBuffer, or volume bounds.
    if (DebugMode == 9)
    {
        AddMBGIDiagnosticPass(GraphBuilder, View, ViewRect, SceneColor, FVector4f(1.0f, 0.0f, 1.0f, 1.0f), TEXT("Static DDGI Diagnostic SVEAlive"));
        return;
    }

    // Debug 11 checks the render resources independently from uploaded DDGI state.
    // Red channel means missing depth, green means GBufferA normals exist, blue means GBufferC base color exists.
    if (DebugMode == 11)
    {
        if (SceneColor)
        {
            AddMBGIDiagnosticPass(
                GraphBuilder,
                View,
                ViewRect,
                SceneColor,
                FVector4f(SceneDepthZ ? 0.0f : 1.0f, GBufferA ? 1.0f : 0.0f, GBufferC ? 1.0f : 0.0f, 1.0f),
                TEXT("Static DDGI Diagnostic RequiredResources"));
        }
        return;
    }

    const FMBGIStaticDDGIRenderState* State = MBGIStaticDDGIRenderer::FindBestStateForView_RenderThread(View);
    if (!State)
    {
        MBGIStaticDDGIRenderer::DebugLogSkip_RenderThread(TEXT("no valid uploaded volume state for this view/scene"));
        if (DebugMode == 10 && SceneColor)
        {
            AddMBGIDiagnosticPass(GraphBuilder, View, ViewRect, SceneColor, FVector4f(1.0f, 0.0f, 0.0f, 1.0f), TEXT("Static DDGI Diagnostic NoUploadedState"));
        }
        return;
    }

    // Debug 10 proves that at least one valid volume state made it to the render thread.
    if (DebugMode == 10)
    {
        AddMBGIDiagnosticPass(GraphBuilder, View, ViewRect, SceneColor, FVector4f(0.0f, 1.0f, 1.0f, 1.0f), TEXT("Static DDGI Diagnostic UploadedStateAlive"));
        return;
    }

    if (!SceneColor || !SceneDepthZ || !GBufferA)
    {
        MBGIStaticDDGIRenderer::DebugLogSkip_RenderThread(TEXT("missing required SceneColor/SceneDepth/GBufferA resources. Forward shading or unsupported render path likely active."));
        return;
    }

    if (ViewRect.IsEmpty())
    {
        return;
    }

    const bool bHasGBufferC = GBufferC != nullptr;

    SCOPE_CYCLE_COUNTER(STAT_MovableBakedGI_ApplyPassSetup);

    FMovableBakedGIPluginPS::FParameters* Parameters = GraphBuilder.AllocParameters<FMovableBakedGIPluginPS::FParameters>();
    Parameters->MBGI_SceneDepthZ = SceneDepthZ;
    Parameters->MBGI_GBufferA = GBufferA;
    // GBufferC can be unavailable in some editor/VR permutations. Normals remain required from
    // GBufferA; base color falls back to GBufferA (a valid, non-aliasing SRV) and the shader uses
    // white base color when MBGI_BlendParams.w == 0. Never fall back to SceneColor here — it is the
    // render target, and binding it as an SRV would alias the RTV.
    Parameters->MBGI_GBufferC = bHasGBufferC ? GBufferC : GBufferA;
    Parameters->MBGI_PointSampler = TStaticSamplerState<SF_Point, AM_Clamp, AM_Clamp, AM_Clamp>::GetRHI();

    Parameters->MBGI_IrradianceA = State->IrradianceA;
    Parameters->MBGI_DistanceA = State->DistanceA;
    Parameters->MBGI_IrradianceB = State->IrradianceB.IsValid() ? State->IrradianceB : State->IrradianceA;
    Parameters->MBGI_DistanceB = State->DistanceB.IsValid() ? State->DistanceB : State->DistanceA;
    const bool bHasProbeOffsets = State->ProbeOffsetTexture.IsValid();
    Parameters->MBGI_ProbeOffsetTexture = bHasProbeOffsets ? State->ProbeOffsetTexture : State->IrradianceA;
    Parameters->MBGI_HasProbeOffsets = bHasProbeOffsets ? 1 : 0;
    Parameters->MBGI_AtlasSampler = TStaticSamplerState<SF_Bilinear, AM_Clamp, AM_Clamp, AM_Clamp>::GetRHI();

    FVector4f Params = State->Params;
    Params.X *= FMath::Clamp(CVarMBGIGlobalStrength.GetValueOnRenderThread(), 0.0f, 10.0f);
    Parameters->MBGI_Params = Params;
    Parameters->MBGI_BlendParams = FVector4f(
        FMath::Clamp(State->BlendParams.X, 0.0f, 1.0f),
        static_cast<float>(DebugMode),
        CVarMBGIVisibility.GetValueOnRenderThread() != 0 ? 1.0f : 0.0f,
        bHasGBufferC ? 1.0f : 0.0f);
    Parameters->MBGI_SkyLightParams = FVector4f(
        FMath::Max(0.0f, State->SkyLightParams.X),
        FMath::Max(0.0f, State->SkyLightParams.Y),
        FMath::Max(0.0f, State->SkyLightParams.Z),
        FMath::Max(0.0f, State->SkyLightParams.W));
    Parameters->MBGI_SkyExcludeFromBox = FMath::Clamp(State->SkyExcludeFromBox, 0.0f, 1.0f);
    const bool bHasRuntimeSky = State->RuntimeSkyTexture.IsValid();
    Parameters->MBGI_RuntimeSkyTexture = bHasRuntimeSky ? State->RuntimeSkyTexture : State->IrradianceA;
    Parameters->MBGI_RuntimeSkySampler = TStaticSamplerState<SF_Bilinear, AM_Wrap, AM_Clamp, AM_Clamp>::GetRHI();
    Parameters->MBGI_HasRuntimeSky = bHasRuntimeSky ? 1 : 0;
    Parameters->MBGI_ProbeCountsAndMaxDistance = FVector4f(
        static_cast<float>(FMath::Max(1, State->ProbeCounts.X)),
        static_cast<float>(FMath::Max(1, State->ProbeCounts.Y)),
        static_cast<float>(FMath::Max(1, State->ProbeCounts.Z)),
        FMath::Max(100.0f, State->MaxTraceDistanceCm));
    Parameters->MBGI_IrradianceAtlasInfo = FVector4f(
        static_cast<float>(FMath::Max(1, State->IrradianceAtlasSize.X)),
        static_cast<float>(FMath::Max(1, State->IrradianceAtlasSize.Y)),
        static_cast<float>(FMath::Max(1, State->IrradianceOctSize + 2)),
        static_cast<float>(FMath::Max(1, State->IrradianceOctSize)));
    Parameters->MBGI_DistanceAtlasInfo = FVector4f(
        static_cast<float>(FMath::Max(1, State->DistanceAtlasSize.X)),
        static_cast<float>(FMath::Max(1, State->DistanceAtlasSize.Y)),
        static_cast<float>(FMath::Max(1, State->DistanceOctSize + 2)),
        static_cast<float>(FMath::Max(1, State->DistanceOctSize)));
    Parameters->MBGI_ViewRectMinAndInvSize = FVector4f(
        static_cast<float>(ViewRect.Min.X),
        static_cast<float>(ViewRect.Min.Y),
        1.0f / FMath::Max(1.0f, static_cast<float>(ViewRect.Width())),
        1.0f / FMath::Max(1.0f, static_cast<float>(ViewRect.Height())));
    Parameters->MBGI_WorldToVolumeRow0 = State->WorldToVolumeRow0;
    Parameters->MBGI_WorldToVolumeRow1 = State->WorldToVolumeRow1;
    Parameters->MBGI_WorldToVolumeRow2 = State->WorldToVolumeRow2;
    Parameters->MBGI_ClipToWorld = FMatrix44f(View.ViewMatrices.GetInvViewProjectionMatrix());

    Parameters->RenderTargets[0] = FRenderTargetBinding(
        SceneColor,
        DebugMode != 0 ? ERenderTargetLoadAction::ENoAction : ERenderTargetLoadAction::ELoad);

    const FGlobalShaderMap* ShaderMap = GetGlobalShaderMap(View.GetFeatureLevel());
    const TShaderMapRef<FMovableBakedGIPluginPS> PixelShader(ShaderMap);

    INC_DWORD_STAT(STAT_MovableBakedGI_RenderedViews);
    RDG_EVENT_SCOPE(GraphBuilder, "MovableBakedGI.Apply %dx%d", ViewRect.Width(), ViewRect.Height());
    FPixelShaderUtils::AddFullscreenPass(
        GraphBuilder,
        ShaderMap,
        RDG_EVENT_NAME("MovableBakedGI.Apply"),
        PixelShader,
        Parameters,
        ViewRect,
        DebugMode != 0
            ? TStaticBlendState<>::GetRHI()
            : TStaticBlendState<CW_RGBA, BO_Add, BF_One, BF_One, BO_Add, BF_Zero, BF_One>::GetRHI(),
        TStaticRasterizerState<>::GetRHI(),
        TStaticDepthStencilState<false, CF_Always>::GetRHI());

    // Debug-probe overlay (GPU impostor spheres), drawn on top of the composited frame, cvar-driven like
    // UE's Volumetric Lightmap visualizer. r.MovableBakedGI.DebugProbes gates/selects the mode (1=irradiance,
    // 2=hit ratio, 3=mean distance). Iterates every uploaded volume so multi-volume scenes show all probes.
    const int32 ProbeMode = CVarMBGIDebugProbes.GetValueOnRenderThread();
    if (ProbeMode > 0)
    {
        const float RadiusCm = CVarMBGIDebugProbeSize.GetValueOnRenderThread();
        const int32 Stride = CVarMBGIDebugProbeStride.GetValueOnRenderThread();
        const int32 MaxCount = CVarMBGIDebugProbeMaxCount.GetValueOnRenderThread();
        const float MaxDrawDist = CVarMBGIDebugProbeMaxDrawDistance.GetValueOnRenderThread();
        const float Exposure = CVarMBGIDebugProbeExposure.GetValueOnRenderThread();
        const bool bToneMap = CVarMBGIDebugProbeToneMap.GetValueOnRenderThread() != 0;
        const bool bDepthTest = CVarMBGIDebugProbeDepthTest.GetValueOnRenderThread() != 0;

        for (const TPair<uint32, FMBGIStaticDDGIRenderState>& Pair : MBGIStaticDDGIRenderer::GVolumeStates)
        {
            AddMBGIProbeDebugPass(
                GraphBuilder, View, ViewRect, SceneColor, SceneDepthZ, Pair.Value,
                ProbeMode, RadiusCm, Stride, MaxCount, MaxDrawDist, Exposure, bToneMap, bDepthTest);
        }
    }
}
