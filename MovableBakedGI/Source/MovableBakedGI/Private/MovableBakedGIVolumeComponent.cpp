#include "MovableBakedGIVolumeComponent.h"

#include "MBGIStaticDDGIAsset.h"
#include "MovableBakedGIRenderer.h"
#include "Engine/World.h"
#include "Misc/Crc.h"
#include "PrimitiveSceneProxy.h"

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

    const FName PropertyName = PropertyChangedEvent.Property ? PropertyChangedEvent.Property->GetFName() : NAME_None;
    const bool bResourceProperty =
        PropertyName == GET_MEMBER_NAME_CHECKED(UMovableBakedGIVolumeComponent, DDGIAsset) ||
        PropertyName == GET_MEMBER_NAME_CHECKED(UMovableBakedGIVolumeComponent, StateAIndex) ||
        PropertyName == GET_MEMBER_NAME_CHECKED(UMovableBakedGIVolumeComponent, StateBIndex);

    QueueRenderStateUpdate(bResourceProperty);
}
#endif

FPrimitiveSceneProxy* UMovableBakedGIVolumeComponent::CreateSceneProxy()
{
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

    OutPayload.IrradianceAtlasSize = DDGIAsset->GetIrradianceAtlasSize();
    OutPayload.DistanceAtlasSize = DDGIAsset->GetDistanceAtlasSize();
    OutPayload.IrradianceA = StateA->IrradianceData;
    OutPayload.DistanceA = StateA->DistanceData;

    uint32 Hash = 2166136261u;
    Hash = FCrc::MemCrc32(&DDGIAsset->DataHash, sizeof(DDGIAsset->DataHash), Hash);
    Hash = FCrc::MemCrc32(&StateAIndex, sizeof(StateAIndex), Hash);
    Hash = FCrc::MemCrc32(&StateBIndex, sizeof(StateBIndex), Hash);

    if (StateB && StateB->HasData() && StateBIndex != StateAIndex)
    {
        OutPayload.IrradianceB = StateB->IrradianceData;
        OutPayload.DistanceB = StateB->DistanceData;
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

    const bool bHasValidB = DDGIAsset->IsStateIndexValid(StateBIndex) && StateBIndex != StateAIndex;
    const float EffectiveBlendAlpha = bHasValidB ? FMath::Clamp(BlendAlpha, 0.0f, 1.0f) : 0.0f;
    State.Params = FVector4f(
        FMath::Max(0.0f, Intensity),
        FMath::Max(0.0f, NormalBiasCm),
        FMath::Max(0.0f, ViewBiasCm),
        bHasValidB ? 1.0f : 0.0f);
    State.BlendParams = FVector4f(EffectiveBlendAlpha, 0.0f, 1.0f, 0.0f);

    const FMatrix WorldToVolumeNDC = GetWorldToVolumeNDC();
    State.WorldToVolumeRow0 = MBGIStaticDDGIComponent::MakeMatrixColumnForShader(WorldToVolumeNDC, 0);
    State.WorldToVolumeRow1 = MBGIStaticDDGIComponent::MakeMatrixColumnForShader(WorldToVolumeNDC, 1);
    State.WorldToVolumeRow2 = MBGIStaticDDGIComponent::MakeMatrixColumnForShader(WorldToVolumeNDC, 2);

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
