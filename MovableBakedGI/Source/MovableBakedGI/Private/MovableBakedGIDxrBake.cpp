#include "MovableBakedGIDxrBake.h"

#include "HAL/IConsoleManager.h"
#include "Misc/EngineVersion.h"

DEFINE_LOG_CATEGORY_STATIC(LogMovableBakedGIDxrBake, Log, All);

void FMovableBakedGIDxrBake::Initialize()
{
    UE_LOG(LogMovableBakedGIDxrBake, Log, TEXT("Static DDGI Editor DXR bake module initialized in UE5.4 Phase-A gate mode. No SceneCapture, no PathTracer capture, no renderer-private ViewExtension/TLAS experiment, and no fake fallback is active."));
}

void FMovableBakedGIDxrBake::Shutdown()
{
}

bool FMovableBakedGIDxrBake::BakeBlocking_GameThread(const FMBGIDDGIDxrBakeInput& Input, FMBGIDDGIDxrBakeOutput& Output, FText& OutError, float TimeoutSeconds)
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

    if (!GRHISupportsRayTracing || !bRayTracingEnabled)
    {
        OutError = FText::FromString(TEXT("Editor DXR bake is not available: current RHI/view is not running with ray tracing enabled. Set Default RHI to DX12, enable Support Hardware Ray Tracing, restart the editor, and verify r.RayTracing=1."));
        return false;
    }

    /*
     * Intentionally no fake implementation here.
     *
     * The previous fix attempted to call renderer-private UE 5.7-style symbols from a UE 5.4 plugin:
     * - FSceneViewExtensionBase::OnPrepareRayTracing
     * - FSceneView::IsRayTracingAllowedForView
     * - FViewInfo::MaterialRayTracingData
     * - Nanite::GetPublicGlobalRayTracingUniformBuffer
     *
     * They are not valid in the user's installed UE 5.4 API/build and produced compile errors.
     * A production Editor-DXR bake must be implemented as a UE 5.4 renderer adapter using the exact
     * local Engine/Source/Runtime/Renderer private API of UE_5.4, or as an Engine plugin/engine patch.
     * Until that adapter exists, this backend fails explicitly instead of silently using SceneCapture,
     * CPU traces, Lumen, or any fallback path.
     */
    OutError = FText::FromString(FString::Printf(
        TEXT("Editor DXR bake is blocked by the UE5.4 Phase-A gate: SceneCapture/PathTracer capture and unvalidated 5.7/5.8-style ViewExtension/RDG/TLAS experiments are not active. No fallback bake was run and the DataAsset was not modified. Engine version: %s. Run Tools/UE54_DXR_API_Audit.ps1 against the local UE_5.4 source before enabling this backend."),
        *FEngineVersion::Current().ToString()));
    return false;
#endif
}
