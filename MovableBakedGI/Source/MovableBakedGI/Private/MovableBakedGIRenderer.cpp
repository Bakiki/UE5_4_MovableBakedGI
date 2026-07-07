#include "MovableBakedGIRenderer.h"

#include "MBGIStaticDDGIAsset.h"

#include "DataDrivenShaderPlatformInfo.h"
#include "DeferredShadingRenderer.h"
#include "GlobalShader.h"
#include "HAL/IConsoleManager.h"
#include "PixelShaderUtils.h"
#include "RenderGraphBuilder.h"
#include "RHICommandList.h"
#include "RHIStaticStates.h"
#include "RHITypes.h"
#include "ScenePrivate.h"
#include "ShaderParameterStruct.h"
#include "Stats/Stats.h"

DEFINE_LOG_CATEGORY_STATIC(LogMovableBakedGIRenderer, Log, All);

DECLARE_STATS_GROUP(TEXT("MovableBakedGI"), STATGROUP_MovableBakedGI, STATCAT_Advanced);
DECLARE_CYCLE_STAT(TEXT("Render Diffuse Indirect Delegate"), STAT_MovableBakedGI_RenderDiffuseIndirectLight, STATGROUP_MovableBakedGI);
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

static TAutoConsoleVariable<int32> CVarMBGIRequirePluginGI(
    TEXT("r.MovableBakedGI.RequirePluginGI"),
    1,
    TEXT("Only render when r.DynamicGlobalIlluminationMethod is Plugin. In UE 5.4 Plugin GI is cvar value 3. 0=allow whenever the delegate is called, 1=require Plugin GI."),
    ECVF_RenderThreadSafe);

static TAutoConsoleVariable<float> CVarMBGIGlobalStrength(
    TEXT("r.MovableBakedGI.GlobalStrength"),
    1.0f,
    TEXT("Global multiplier for Static DDGI. Use per-volume Intensity first."),
    ECVF_RenderThreadSafe);

static TAutoConsoleVariable<int32> CVarMBGIDebug(
    TEXT("r.MovableBakedGI.Debug"),
    0,
    TEXT("Static DDGI debug view. 0=normal, 1=GI only, 2=volume mask, 3=local UVW, 4=base color, 5=raw irradiance, 6=blend alpha, 7=probe cell index, 8=visibility weight, 9=delegate alive, 10=plugin/state upload, 11=required resources."),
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

namespace MBGIStaticDDGIRenderer
{
    // UE 5.4: unreal.DynamicGlobalIlluminationMethod.PLUGIN has cvar value 3.
    // Do not use the RTXGI sample value from other branches/versions here.
    static constexpr int32 UE54_PLUGIN_GI_CVAR_VALUE = 3;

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

    static int32 GetDynamicGIMethod_RenderThread()
    {
        IConsoleVariable* DynamicGIMethod = IConsoleManager::Get().FindConsoleVariable(TEXT("r.DynamicGlobalIlluminationMethod"));
        return DynamicGIMethod ? DynamicGIMethod->GetInt() : -1;
    }

    static bool IsPluginGIMethodEnabled_RenderThread()
    {
        return GetDynamicGIMethod_RenderThread() == UE54_PLUGIN_GI_CVAR_VALUE;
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

    static const FMBGIStaticDDGIRenderState* FindBestStateForView_RenderThread(const FViewInfo& View)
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
    const FViewInfo& View,
    FRDGTextureRef SceneColor,
    const FVector4f& Color,
    const TCHAR* EventName)
{
    (void)EventName;
    if (!SceneColor || View.ViewRect.IsEmpty())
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
        View.ViewRect,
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
        SHADER_PARAMETER_SAMPLER(SamplerState, MBGI_AtlasSampler)

        SHADER_PARAMETER(FVector4f, MBGI_Params)
        SHADER_PARAMETER(FVector4f, MBGI_BlendParams)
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

FMovableBakedGIRenderer::FMovableBakedGIRenderer() = default;

FMovableBakedGIRenderer::~FMovableBakedGIRenderer()
{
    Deinitialize();
}

void FMovableBakedGIRenderer::Initialize()
{
    if (!RenderDiffuseIndirectLightHandle.IsValid())
    {
        RenderDiffuseIndirectLightHandle = FGlobalIlluminationPluginDelegates::RenderDiffuseIndirectLight().AddStatic(&FMovableBakedGIRenderer::RenderDiffuseIndirectLight);
        UE_LOG(LogMovableBakedGIRenderer, Log, TEXT("Static DDGI registered Dynamic GI Plugin diffuse-indirect delegate."));
    }
}

void FMovableBakedGIRenderer::Deinitialize()
{
    if (RenderDiffuseIndirectLightHandle.IsValid())
    {
        FGlobalIlluminationPluginDelegates::RenderDiffuseIndirectLight().Remove(RenderDiffuseIndirectLightHandle);
        RenderDiffuseIndirectLightHandle.Reset();
    }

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

    StoredState = State;

    if (UploadPayload.IsValid())
    {
        FRHICommandListImmediate& RHICmdList = FRHICommandListExecutor::GetImmediateCommandList();
        StoredState.IrradianceA = MBGIStaticDDGIRenderer::CreateAndUploadAtlas_RenderThread(RHICmdList, TEXT("MBGI_IrradianceA"), UploadPayload->IrradianceAtlasSize, UploadPayload->IrradianceA);
        StoredState.DistanceA = MBGIStaticDDGIRenderer::CreateAndUploadAtlas_RenderThread(RHICmdList, TEXT("MBGI_DistanceA"), UploadPayload->DistanceAtlasSize, UploadPayload->DistanceA);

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

void FMovableBakedGIRenderer::RenderDiffuseIndirectLight(
    const FScene& Scene,
    const FViewInfo& View,
    FRDGBuilder& GraphBuilder,
    FGlobalIlluminationPluginResources& Resources)
{
    SCOPE_CYCLE_COUNTER(STAT_MovableBakedGI_RenderDiffuseIndirectLight);

    const int32 DebugMode = CVarMBGIDebug.GetValueOnRenderThread();

    if (CVarMBGIEnable.GetValueOnRenderThread() == 0)
    {
        MBGIStaticDDGIRenderer::DebugLogSkip_RenderThread(TEXT("r.MovableBakedGI.Enable is 0"));
        return;
    }

    // Debug 9 proves the UE Dynamic-GI plugin delegate and SceneColor write path are alive.
    // It intentionally does not require an uploaded DDGI state, depth, GBuffer, or volume bounds.
    if (DebugMode == 9)
    {
        AddMBGIDiagnosticPass(GraphBuilder, View, Resources.SceneColor, FVector4f(1.0f, 0.0f, 1.0f, 1.0f), TEXT("Static DDGI Diagnostic DelegateAlive"));
        return;
    }

    if (CVarMBGIRequirePluginGI.GetValueOnRenderThread() != 0 && !MBGIStaticDDGIRenderer::IsPluginGIMethodEnabled_RenderThread())
    {
        if (CVarMBGIDebugLog.GetValueOnRenderThread() != 0)
        {
            UE_LOG(LogMovableBakedGIRenderer, Warning, TEXT("Static DDGI skipped: r.DynamicGlobalIlluminationMethod=%d, expected UE 5.4 Plugin value %d."),
                MBGIStaticDDGIRenderer::GetDynamicGIMethod_RenderThread(),
                MBGIStaticDDGIRenderer::UE54_PLUGIN_GI_CVAR_VALUE);
        }

        // Yellow diagnostic means the UE delegate was called, but this plugin rejected the pass because
        // the project/post-process GI method is not the UE 5.4 Plugin enum value.
        if (DebugMode == 10 && Resources.SceneColor)
        {
            AddMBGIDiagnosticPass(GraphBuilder, View, Resources.SceneColor, FVector4f(1.0f, 1.0f, 0.0f, 1.0f), TEXT("Static DDGI Diagnostic WrongGIMethod"));
        }
        return;
    }

    // Debug 11 checks the render resources independently from uploaded DDGI state.
    // Red channel means missing depth, green means GBufferA normals exist, blue means GBufferC base color exists.
    if (DebugMode == 11)
    {
        if (Resources.SceneColor)
        {
            AddMBGIDiagnosticPass(
                GraphBuilder,
                View,
                Resources.SceneColor,
                FVector4f(Resources.SceneDepthZ ? 0.0f : 1.0f, Resources.GBufferA ? 1.0f : 0.0f, Resources.GBufferC ? 1.0f : 0.0f, 1.0f),
                TEXT("Static DDGI Diagnostic RequiredResources"));
        }
        return;
    }

    const FMBGIStaticDDGIRenderState* State = MBGIStaticDDGIRenderer::FindBestStateForView_RenderThread(View);
    if (!State)
    {
        MBGIStaticDDGIRenderer::DebugLogSkip_RenderThread(TEXT("no valid uploaded volume state for this view/scene"));
        if (DebugMode == 10 && Resources.SceneColor)
        {
            AddMBGIDiagnosticPass(GraphBuilder, View, Resources.SceneColor, FVector4f(1.0f, 0.0f, 0.0f, 1.0f), TEXT("Static DDGI Diagnostic NoUploadedState"));
        }
        return;
    }

    // Debug 10 proves that at least one valid volume state made it to the render thread.
    if (DebugMode == 10)
    {
        AddMBGIDiagnosticPass(GraphBuilder, View, Resources.SceneColor, FVector4f(0.0f, 1.0f, 1.0f, 1.0f), TEXT("Static DDGI Diagnostic UploadedStateAlive"));
        return;
    }

    if (!Resources.SceneColor || !Resources.SceneDepthZ || !Resources.GBufferA)
    {
        MBGIStaticDDGIRenderer::DebugLogSkip_RenderThread(TEXT("missing required SceneColor/SceneDepth/GBufferA resources. Forward shading or unsupported render path likely active."));
        return;
    }

    const bool bHasGBufferC = Resources.GBufferC != nullptr;

    const FIntRect ViewRect = View.ViewRect;
    if (ViewRect.IsEmpty())
    {
        return;
    }

    SCOPE_CYCLE_COUNTER(STAT_MovableBakedGI_ApplyPassSetup);

    FMovableBakedGIPluginPS::FParameters* Parameters = GraphBuilder.AllocParameters<FMovableBakedGIPluginPS::FParameters>();
    Parameters->MBGI_SceneDepthZ = Resources.SceneDepthZ;
    Parameters->MBGI_GBufferA = Resources.GBufferA;
    // GBufferC can be unavailable in some editor/VR permutations. Normals remain required
    // from GBufferA; base color falls back to white if GBufferC is not provided.
    Parameters->MBGI_GBufferC = bHasGBufferC ? Resources.GBufferC : Resources.SceneColor;
    Parameters->MBGI_PointSampler = TStaticSamplerState<SF_Point, AM_Clamp, AM_Clamp, AM_Clamp>::GetRHI();

    Parameters->MBGI_IrradianceA = State->IrradianceA;
    Parameters->MBGI_DistanceA = State->DistanceA;
    Parameters->MBGI_IrradianceB = State->IrradianceB.IsValid() ? State->IrradianceB : State->IrradianceA;
    Parameters->MBGI_DistanceB = State->DistanceB.IsValid() ? State->DistanceB : State->DistanceA;
    Parameters->MBGI_AtlasSampler = TStaticSamplerState<SF_Bilinear, AM_Clamp, AM_Clamp, AM_Clamp>::GetRHI();

    FVector4f Params = State->Params;
    Params.X *= FMath::Clamp(CVarMBGIGlobalStrength.GetValueOnRenderThread(), 0.0f, 10.0f);
    Parameters->MBGI_Params = Params;
    Parameters->MBGI_BlendParams = FVector4f(
        FMath::Clamp(State->BlendParams.X, 0.0f, 1.0f),
        static_cast<float>(CVarMBGIDebug.GetValueOnRenderThread()),
        CVarMBGIVisibility.GetValueOnRenderThread() != 0 ? 1.0f : 0.0f,
        bHasGBufferC ? 1.0f : 0.0f);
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
        Resources.SceneColor,
        CVarMBGIDebug.GetValueOnRenderThread() != 0 ? ERenderTargetLoadAction::ENoAction : ERenderTargetLoadAction::ELoad);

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
        CVarMBGIDebug.GetValueOnRenderThread() != 0
            ? TStaticBlendState<>::GetRHI()
            : TStaticBlendState<CW_RGBA, BO_Add, BF_One, BF_One, BO_Add, BF_Zero, BF_One>::GetRHI(),
        TStaticRasterizerState<>::GetRHI(),
        TStaticDepthStencilState<false, CF_Always>::GetRHI());
}
