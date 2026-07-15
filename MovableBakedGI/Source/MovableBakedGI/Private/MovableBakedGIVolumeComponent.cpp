#include "MovableBakedGIVolumeComponent.h"

#include "MBGIStaticDDGIAsset.h"

#include "DynamicMeshBuilder.h"
#include "Engine/Engine.h"
#include "MovableBakedGIRenderer.h"
#include "Engine/World.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Kismet/KismetRenderingLibrary.h"
#include "Materials/MaterialInterface.h"
#include "HAL/IConsoleManager.h"
#include "Math/Float16Color.h"
#include "Misc/Crc.h"
#include "PrimitiveSceneProxy.h"
#include "SceneManagement.h"
#include "TextureResource.h"

DEFINE_LOG_CATEGORY_STATIC(LogMovableBakedGIVolumeComponent, Log, All);

namespace MBGIStaticDDGIComponent
{
    static TArray<TWeakObjectPtr<UMovableBakedGIVolumeComponent>> GRegisteredVolumes;
    static uint32 GNextVolumeId = 1;

    static FVector4f MakeMatrixColumnForShader(const FMatrix& WorldToVolumeNDC, int32 ColumnIndex)
    {
        return FVector4f(
            static_cast<float>(WorldToVolumeNDC.M[0][ColumnIndex]),
            static_cast<float>(WorldToVolumeNDC.M[1][ColumnIndex]),
            static_cast<float>(WorldToVolumeNDC.M[2][ColumnIndex]),
            static_cast<float>(WorldToVolumeNDC.M[3][ColumnIndex]));
    }
}

UMovableBakedGIVolumeComponent::UMovableBakedGIVolumeComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
    bTickInEditor = false;
    SetCollisionEnabled(ECollisionEnabled::NoCollision);
    SetGenerateOverlapEvents(false);
    bUseAsOccluder = false;

    // The whole point of this plugin is a relocatable probe volume: moving the actor re-pushes
    // WorldToVolume to the render thread (see OnUpdateTransform), so the baked field follows it.
    // Static mobility would block runtime moves (BP SetWorldLocation / attach-to-player), so the
    // volume is Movable by default. Existing placed instances that never stored a Mobility delta
    // inherit this new default via delta serialization.
    Mobility = EComponentMobility::Movable;
}

void UMovableBakedGIVolumeComponent::PostLoad()
{
    Super::PostLoad();
    PrimaryComponentTick.bCanEverTick = false;
}

void UMovableBakedGIVolumeComponent::OnRegister()
{
    Super::OnRegister();

    if (VolumeId == 0)
    {
        VolumeId = MBGIStaticDDGIComponent::GNextVolumeId++;
        if (MBGIStaticDDGIComponent::GNextVolumeId == 0)
        {
            MBGIStaticDDGIComponent::GNextVolumeId = 1;
        }
    }

    MBGIStaticDDGIComponent::GRegisteredVolumes.RemoveAll([](const TWeakObjectPtr<UMovableBakedGIVolumeComponent>& Existing)
    {
        return !Existing.IsValid();
    });
    MBGIStaticDDGIComponent::GRegisteredVolumes.AddUnique(this);

    QueueRenderStateUpdate(true);
}

void UMovableBakedGIVolumeComponent::UpdateRuntimeSkyRenderTarget()
{
    UWorld* World = GetWorld();
    if (!bUseSkyMaterial || !SkyMaterial || !World)
    {
        SkyRuntimeRT = nullptr; // outside-volume fill falls back to the flat Sky Colour
        LastRenderedSkyMaterial = nullptr;
        return;
    }

    // The equirect sky is independent of the volume transform, so only (re)render when the material changed.
    // This keeps box-handle drags / property tweaks cheap (they push the render state many times per second).
    if (SkyRuntimeRT && LastRenderedSkyMaterial == SkyMaterial)
    {
        return;
    }

    if (!SkyRuntimeRT)
    {
        // Small equirect: sampled by surface normal it gives a soft, diffuse-like sky fill for objects outside
        // any volume, matching the same material sky the bake used inside the volume.
        SkyRuntimeRT = NewObject<UTextureRenderTarget2D>(this);
        SkyRuntimeRT->RenderTargetFormat = RTF_RGBA16f; // HDR
        SkyRuntimeRT->bForceLinearGamma = true;
        SkyRuntimeRT->ClearColor = FLinearColor::Black;
        SkyRuntimeRT->InitAutoFormat(64, 32);
        SkyRuntimeRT->UpdateResourceImmediate(true);
    }

    UKismetRenderingLibrary::DrawMaterialToRenderTarget(World, SkyRuntimeRT, SkyMaterial);
    LastRenderedSkyMaterial = SkyMaterial;
}

void UMovableBakedGIVolumeComponent::OnUnregister()
{
    QueueRenderStateRemove();
    MBGIStaticDDGIComponent::GRegisteredVolumes.Remove(this);
    Super::OnUnregister();
}

void UMovableBakedGIVolumeComponent::OnUpdateTransform(EUpdateTransformFlags UpdateTransformFlags, ETeleportType Teleport)
{
    Super::OnUpdateTransform(UpdateTransformFlags, Teleport);
    QueueRenderStateUpdate(false);
}

#if WITH_EDITOR
void UMovableBakedGIVolumeComponent::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
    Super::PostEditChangeProperty(PropertyChangedEvent);

    // Apply once the edit is finalized, not on every interactive mouse-move. A slider drag fires hundreds
    // of interactive changes per second, and pushing the render state on each floods the render thread with
    // transient memory churn. In the editor the viewport refreshes when you release the slider; at runtime,
    // Blueprint changes go through SetIntensity / SetBlendAlpha, which push immediately.
    if (PropertyChangedEvent.ChangeType == EPropertyChangeType::Interactive)
    {
        return;
    }

    const FName PropertyName = PropertyChangedEvent.Property ? PropertyChangedEvent.Property->GetFName() : NAME_None;
    const bool bResourceProperty =
        PropertyName == GET_MEMBER_NAME_CHECKED(UMovableBakedGIVolumeComponent, DDGIAsset) ||
        PropertyName == GET_MEMBER_NAME_CHECKED(UMovableBakedGIVolumeComponent, StateAIndex) ||
        PropertyName == GET_MEMBER_NAME_CHECKED(UMovableBakedGIVolumeComponent, StateBIndex);

    QueueRenderStateUpdate(bResourceProperty);
    RefreshViewportDebugProxy();
}
#endif


FPrimitiveSceneProxy* UMovableBakedGIVolumeComponent::CreateSceneProxy()
{
    // Probe visualization moved to the GPU impostor pass in the SceneViewExtension (AddMBGIProbeDebugPass),
    // so this component no longer needs a render proxy: the editor box + handles are drawn by the component
    // visualizer, and the debug probes read the uploaded render state (GVolumeStates) directly on the GPU.
    return nullptr;
}

FBoxSphereBounds UMovableBakedGIVolumeComponent::CalcBounds(const FTransform& LocalToWorld) const
{
    const FVector Extent = DDGIAsset ? DDGIAsset->VolumeLocalExtent : FVector(100.0, 100.0, 100.0);
    const FBox LocalBox(-Extent, Extent);
    return FBoxSphereBounds(LocalBox.TransformBy(LocalToWorld));
}

void UMovableBakedGIVolumeComponent::SetBlendAlpha(float NewBlendAlpha)
{
    const float Clamped = FMath::Clamp(NewBlendAlpha, 0.0f, 1.0f);
    if (!FMath::IsNearlyEqual(BlendAlpha, Clamped, KINDA_SMALL_NUMBER))
    {
        BlendAlpha = Clamped;
        QueueRenderStateUpdate(false);
    }
}

void UMovableBakedGIVolumeComponent::SetIntensity(float NewIntensity)
{
    const float Clamped = FMath::Max(0.0f, NewIntensity);
    if (!FMath::IsNearlyEqual(Intensity, Clamped, KINDA_SMALL_NUMBER))
    {
        Intensity = Clamped;
        QueueRenderStateUpdate(false); // params-only push; no atlas re-upload
    }
}

void UMovableBakedGIVolumeComponent::SetStateAIndex(int32 NewStateAIndex)
{
    NewStateAIndex = FMath::Max(0, NewStateAIndex);
    if (StateAIndex != NewStateAIndex)
    {
        StateAIndex = NewStateAIndex;
        QueueRenderStateUpdate(true);
    }
}

void UMovableBakedGIVolumeComponent::SetStateBIndex(int32 NewStateBIndex)
{
    NewStateBIndex = FMath::Max(0, NewStateBIndex);
    if (StateBIndex != NewStateBIndex)
    {
        StateBIndex = NewStateBIndex;
        QueueRenderStateUpdate(true);
    }
}

void UMovableBakedGIVolumeComponent::ApplyAsset()
{
    QueueRenderStateUpdate(true);
}

bool UMovableBakedGIVolumeComponent::ValidateAsset(FText& OutMessage) const
{
    if (!DDGIAsset)
    {
        OutMessage = FText::FromString(TEXT("No DDGI asset assigned."));
        return false;
    }

    if (!DDGIAsset->ValidateAsset(OutMessage))
    {
        return false;
    }

    if (!DDGIAsset->IsStateIndexValid(StateAIndex))
    {
        OutMessage = FText::FromString(TEXT("State A has no valid DDGI data."));
        return false;
    }

    if (StateBIndex != StateAIndex && !DDGIAsset->IsStateIndexValid(StateBIndex))
    {
        OutMessage = FText::FromString(TEXT("State B has no valid DDGI data. Blend endpoint A will still work, but A/B blending needs a baked B state."));
        return false;
    }

    OutMessage = FText::FromString(TEXT("DDGI component and asset are valid."));
    return true;
}

void UMovableBakedGIVolumeComponent::NotifyAssetChanged()
{
    LastUploadedRuntimeHash = 0;
    QueueRenderStateUpdate(true);
}

void UMovableBakedGIVolumeComponent::NotifyBakeCompleted(int32 BakedStateIndex)
{
    LastUploadedRuntimeHash = 0;
    QueueRenderStateUpdate(true);
    RefreshViewportDebugProxy();
}

void UMovableBakedGIVolumeComponent::RefreshViewportDebugProxy()
{
    MarkRenderStateDirty();
}

bool UMovableBakedGIVolumeComponent::HasValidRuntimeState() const
{
    return DDGIAsset && DDGIAsset->IsStateIndexValid(StateAIndex);
}

FMatrix UMovableBakedGIVolumeComponent::GetWorldToVolumeNDC() const
{
    const FVector Extent = DDGIAsset ? DDGIAsset->VolumeLocalExtent : FVector(100.0, 100.0, 100.0);
    const FVector SafeExtent(
        FMath::Max(1.0, Extent.X),
        FMath::Max(1.0, Extent.Y),
        FMath::Max(1.0, Extent.Z));

    const FMatrix WorldToLocal = GetComponentTransform().ToInverseMatrixWithScale();
    const FScaleMatrix LocalToNDC(FVector(1.0 / SafeExtent.X, 1.0 / SafeExtent.Y, 1.0 / SafeExtent.Z));
    return WorldToLocal * LocalToNDC;
}

// A state may only be used if it was baked at the asset's current probe grid. ProbeCounts is asset-wide but
// each state stores its own atlas, so a state baked at a different grid - even the same total with a different
// X/Y/Z split, which the byte-size guard cannot catch - reads back scrambled through the current addressing.
// Zero = legacy/unknown (baked before BakedProbeCounts existed); those defer to the byte-size guard.
static bool MBGI_IsStateProbeLayoutCompatible(const FMBGIDDGIState* State, const FIntVector& ExpectedCounts)
{
    return !State || State->BakedProbeCounts == FIntVector::ZeroValue || State->BakedProbeCounts == ExpectedCounts;
}

bool UMovableBakedGIVolumeComponent::BuildRenderUploadPayload(FMBGIStaticDDGIUploadPayload& OutPayload) const
{
    if (!HasValidRuntimeState())
    {
        return false;
    }

    const FMBGIDDGIState* StateA = DDGIAsset->GetState(StateAIndex);
    const FMBGIDDGIState* StateB = DDGIAsset->GetState(StateBIndex);
    if (!StateA || !StateA->HasData())
    {
        return false;
    }

    const FIntVector ExpectedCounts = DDGIAsset->ProbeCounts;
    if (!MBGI_IsStateProbeLayoutCompatible(StateA, ExpectedCounts))
    {
        UE_LOG(LogMovableBakedGIVolumeComponent, Warning,
            TEXT("Static DDGI: state A '%s' (index %d) was baked at %dx%dx%d but the asset probe grid is now %dx%dx%d. Re-bake this state - GI is disabled until then."),
            *StateA->StateName.ToString(), StateAIndex,
            StateA->BakedProbeCounts.X, StateA->BakedProbeCounts.Y, StateA->BakedProbeCounts.Z,
            ExpectedCounts.X, ExpectedCounts.Y, ExpectedCounts.Z);
        return false;
    }

    OutPayload.IrradianceAtlasSize = DDGIAsset->GetIrradianceAtlasSize();
    OutPayload.DistanceAtlasSize = DDGIAsset->GetDistanceAtlasSize();
    OutPayload.IrradianceA = StateA->IrradianceData;
    OutPayload.DistanceA = StateA->DistanceData;
    OutPayload.IrradianceFormatA = StateA->IrradianceFormat;
    OutPayload.DistanceFormatA = StateA->DistanceFormat;
    OutPayload.ProbeOffsetData = StateA->ProbeOffsetData; // per-probe relocation (empty = grid)
    OutPayload.ProbeCount = DDGIAsset->GetProbeCount();

    uint32 Hash = 2166136261u;
    Hash = FCrc::MemCrc32(&DDGIAsset->DataHash, sizeof(DDGIAsset->DataHash), Hash);
    Hash = FCrc::MemCrc32(&StateAIndex, sizeof(StateAIndex), Hash);
    Hash = FCrc::MemCrc32(&StateBIndex, sizeof(StateBIndex), Hash);

    if (StateB && StateB->HasData() && StateBIndex != StateAIndex)
    {
        if (MBGI_IsStateProbeLayoutCompatible(StateB, ExpectedCounts))
        {
            OutPayload.IrradianceB = StateB->IrradianceData;
            OutPayload.DistanceB = StateB->DistanceData;
            OutPayload.IrradianceFormatB = StateB->IrradianceFormat;
            OutPayload.DistanceFormatB = StateB->DistanceFormat;
        }
        else
        {
            UE_LOG(LogMovableBakedGIVolumeComponent, Warning,
                TEXT("Static DDGI: state B '%s' (index %d) was baked at %dx%dx%d but the asset probe grid is now %dx%dx%d. Re-bake or reassign it - blend is disabled for now."),
                *StateB->StateName.ToString(), StateBIndex,
                StateB->BakedProbeCounts.X, StateB->BakedProbeCounts.Y, StateB->BakedProbeCounts.Z,
                ExpectedCounts.X, ExpectedCounts.Y, ExpectedCounts.Z);
        }
    }

    OutPayload.RuntimeHash = Hash;
    return true;
}

void UMovableBakedGIVolumeComponent::QueueRenderStateUpdate(bool bUploadResources)
{
    QueueRenderStateUpdateInternal(bUploadResources);
}

void UMovableBakedGIVolumeComponent::QueueRenderStateUpdateInternal(bool bUploadResources)
{
    if (!IsRegistered() || VolumeId == 0 || !HasValidRuntimeState())
    {
        QueueRenderStateRemove();
        return;
    }

    FText ValidationMessage;
    if (!DDGIAsset->ValidateAsset(ValidationMessage))
    {
        UE_LOG(LogMovableBakedGIVolumeComponent, Warning, TEXT("%s"), *ValidationMessage.ToString());
        QueueRenderStateRemove();
        return;
    }

    // Keep the runtime sky render target current (renders SkyMaterial, or clears it when off) so the
    // outside-volume fill samples the same sky the bake used.
    UpdateRuntimeSkyRenderTarget();

    TSharedPtr<FMBGIStaticDDGIUploadPayload, ESPMode::ThreadSafe> UploadPayload;
    FMBGIStaticDDGIUploadPayload TempPayload;
    if (bUploadResources && BuildRenderUploadPayload(TempPayload))
    {
        // Event-based uploads are cheap and deterministic. Do not suppress an explicit upload
        // solely because the hash matches: if an earlier RHI upload failed or resources were
        // released, Apply Asset / Bake Completed must be able to repair the runtime state.
        LastUploadedRuntimeHash = TempPayload.RuntimeHash != 0 ? TempPayload.RuntimeHash : 1;
        UploadPayload = MakeShared<FMBGIStaticDDGIUploadPayload, ESPMode::ThreadSafe>(MoveTemp(TempPayload));
    }

    FMBGIStaticDDGIRenderState State;
    State.VolumeId = VolumeId;
    State.RuntimeHash = LastUploadedRuntimeHash;
    State.Priority = Priority;
    State.SourceScene = GetWorld() ? GetWorld()->Scene : nullptr;
    State.ProbeCounts = DDGIAsset->ProbeCounts;
    State.IrradianceAtlasSize = DDGIAsset->GetIrradianceAtlasSize();
    State.DistanceAtlasSize = DDGIAsset->GetDistanceAtlasSize();
    State.IrradianceOctSize = DDGIAsset->IrradianceOctSize;
    State.DistanceOctSize = DDGIAsset->DistanceOctSize;
    State.MaxTraceDistanceCm = DDGIAsset->MaxTraceDistanceCm;

    // A layout-incompatible B is dropped from the blend (see BuildRenderUploadPayload); keep Params.w in sync
    // so the shader never treats it as present, even on non-resource updates.
    const bool bHasValidB = DDGIAsset->IsStateIndexValid(StateBIndex) && StateBIndex != StateAIndex
        && MBGI_IsStateProbeLayoutCompatible(DDGIAsset->GetState(StateBIndex), DDGIAsset->ProbeCounts);
    const float EffectiveBlendAlpha = bHasValidB ? FMath::Clamp(BlendAlpha, 0.0f, 1.0f) : 0.0f;
    State.Params = FVector4f(
        FMath::Max(0.0f, Intensity),
        1.0f,   // fixed normal bias (cm)
        0.0f,   // no view bias (stereo/VR-consistent)
        bHasValidB ? 1.0f : 0.0f);
    State.BlendParams = FVector4f(EffectiveBlendAlpha, 0.0f, 1.0f, 0.0f);

    // The legacy runtime "reject / bleed-boost / sky-reject / curve / probe-sharpness" distortion machinery is
    // gone - the runtime now shows the baked GI undistorted with standard trilinear probe blending.

    // Plugin sky fill: flat SkyColour * IntensityScale, faded out inside the box by ExcludeFromBoundingBox.
    State.SkyLightParams = FVector4f(
        FMath::Max(0.0f, SkyColor.R),
        FMath::Max(0.0f, SkyColor.G),
        FMath::Max(0.0f, SkyColor.B),
        FMath::Max(0.0f, SkyLightIntensityScale));
    State.SkyExcludeFromBox = FMath::Clamp(ExcludeFromBoundingBox, 0.0f, 1.0f);

    // When a sky material is used, the outside-volume fill samples this equirect texture by normal instead of
    // the flat Sky Colour. Invalid = flat fill.
    State.RuntimeSkyTexture = (bUseSkyMaterial && SkyRuntimeRT && SkyRuntimeRT->GetResource())
        ? SkyRuntimeRT->GetResource()->TextureRHI
        : nullptr;

    const FMatrix WorldToVolumeNDC = GetWorldToVolumeNDC();
    State.WorldToVolumeRow0 = MBGIStaticDDGIComponent::MakeMatrixColumnForShader(WorldToVolumeNDC, 0);
    State.WorldToVolumeRow1 = MBGIStaticDDGIComponent::MakeMatrixColumnForShader(WorldToVolumeNDC, 1);
    State.WorldToVolumeRow2 = MBGIStaticDDGIComponent::MakeMatrixColumnForShader(WorldToVolumeNDC, 2);

    // World-space probe-grid basis for the debug-probe visualization (see FMBGIStaticDDGIRenderState).
    // Local probe = Lerp(-Extent,+Extent, i/(Counts-1)); the component transform (rotation+scale+translation)
    // takes it to world. Axes use TransformVector (no translation) so they stay pure edge vectors.
    {
        const FVector GridExtent = DDGIAsset->VolumeLocalExtent.ComponentMax(FVector(1.0, 1.0, 1.0));
        const FTransform& Xf = GetComponentTransform();
        const FVector OriginW = Xf.TransformPosition(FVector(-GridExtent.X, -GridExtent.Y, -GridExtent.Z));
        const FVector AxisXW = Xf.TransformVector(FVector(2.0 * GridExtent.X, 0.0, 0.0));
        const FVector AxisYW = Xf.TransformVector(FVector(0.0, 2.0 * GridExtent.Y, 0.0));
        const FVector AxisZW = Xf.TransformVector(FVector(0.0, 0.0, 2.0 * GridExtent.Z));
        State.ProbeGridWorldOrigin = FVector4f((float)OriginW.X, (float)OriginW.Y, (float)OriginW.Z, 0.0f);
        State.ProbeGridWorldAxisX = FVector4f((float)AxisXW.X, (float)AxisXW.Y, (float)AxisXW.Z, 0.0f);
        State.ProbeGridWorldAxisY = FVector4f((float)AxisYW.X, (float)AxisYW.Y, (float)AxisYW.Z, 0.0f);
        State.ProbeGridWorldAxisZ = FVector4f((float)AxisZW.X, (float)AxisZW.Y, (float)AxisZW.Z, 0.0f);
    }

    ENQUEUE_RENDER_COMMAND(MBGI_SetStaticDDGIState)(
        [State, UploadPayload](FRHICommandListImmediate& RHICmdList)
        {
            FMovableBakedGIRenderer::SetVolumeState_RenderThread(State, UploadPayload);
        });
}

void UMovableBakedGIVolumeComponent::QueueRenderStateRemove()
{
    const uint32 Id = VolumeId;
    if (Id == 0)
    {
        return;
    }

    ENQUEUE_RENDER_COMMAND(MBGI_RemoveStaticDDGIState)(
        [Id](FRHICommandListImmediate& RHICmdList)
        {
            FMovableBakedGIRenderer::RemoveVolumeState_RenderThread(Id);
        });
}

void UMovableBakedGIVolumeComponent::GetActiveVolumes(TArray<UMovableBakedGIVolumeComponent*>& OutVolumes, const UWorld* World, bool bRequireValidAsset)
{
    OutVolumes.Reset();

    MBGIStaticDDGIComponent::GRegisteredVolumes.RemoveAll([](const TWeakObjectPtr<UMovableBakedGIVolumeComponent>& Existing)
    {
        return !Existing.IsValid();
    });

    for (const TWeakObjectPtr<UMovableBakedGIVolumeComponent>& WeakVolume : MBGIStaticDDGIComponent::GRegisteredVolumes)
    {
        UMovableBakedGIVolumeComponent* Volume = WeakVolume.Get();
        if (!Volume || (World && Volume->GetWorld() != World))
        {
            continue;
        }

        if (bRequireValidAsset && !Volume->HasValidRuntimeState())
        {
            continue;
        }

        OutVolumes.Add(Volume);
    }

    OutVolumes.Sort([](const UMovableBakedGIVolumeComponent& A, const UMovableBakedGIVolumeComponent& B)
    {
        return A.Priority > B.Priority;
    });
}

UMovableBakedGIVolumeComponent* UMovableBakedGIVolumeComponent::GetFirstActiveVolume(const UWorld* World)
{
    TArray<UMovableBakedGIVolumeComponent*> Volumes;
    GetActiveVolumes(Volumes, World, true);
    return Volumes.Num() > 0 ? Volumes[0] : nullptr;
}
