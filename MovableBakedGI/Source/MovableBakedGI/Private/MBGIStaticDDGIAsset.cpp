#include "MBGIStaticDDGIAsset.h"

#include "Misc/Crc.h"
#include "Misc/EngineVersion.h"
#if WITH_EDITOR
#include "MovableBakedGIVolumeActor.h"
#include "MovableBakedGIVolumeComponent.h"
#include "UObject/UnrealType.h"
#endif

namespace MBGIStaticDDGIAsset
{
    static FIntPoint ComputeAtlasSize(int32 ProbeCount, int32 TileOuterSize)
    {
        ProbeCount = FMath::Max(1, ProbeCount);
        TileOuterSize = FMath::Max(1, TileOuterSize);

        const int32 TilesPerRow = FMath::Max(1, FMath::CeilToInt(FMath::Sqrt(static_cast<float>(ProbeCount))));
        const int32 TileRows = FMath::CeilToInt(static_cast<float>(ProbeCount) / static_cast<float>(TilesPerRow));
        return FIntPoint(TilesPerRow * TileOuterSize, TileRows * TileOuterSize);
    }
}

#if WITH_EDITOR
void UMBGIStaticDDGIAsset::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
    Super::PostEditChangeProperty(PropertyChangedEvent);

    AssetVersion = MBGI_STATIC_DDGI_ASSET_VERSION;
    EngineVersion = FEngineVersion::Current().ToString();

    TArray<UMovableBakedGIVolumeComponent*> ReferencingVolumes;
    UMovableBakedGIVolumeComponent::GetActiveVolumes(ReferencingVolumes, nullptr, false);

    for (UMovableBakedGIVolumeComponent* VolumeComponent : ReferencingVolumes)
    {
        if (VolumeComponent && VolumeComponent->DDGIAsset == this)
        {
            VolumeComponent->UpdateBounds();
            VolumeComponent->NotifyAssetChanged();

            if (AMovableBakedGIVolumeActor* VolumeActor = Cast<AMovableBakedGIVolumeActor>(VolumeComponent->GetOwner()))
            {
                VolumeActor->UpdateBoundsPreview();
            }
        }
    }
}
#endif

bool UMBGIStaticDDGIAsset::IsStateIndexValid(int32 Index) const
{
    return States.IsValidIndex(Index) && States[Index].HasData();
}

int32 UMBGIStaticDDGIAsset::GetProbeCount() const
{
    return FMath::Max(1, ProbeCounts.X) * FMath::Max(1, ProbeCounts.Y) * FMath::Max(1, ProbeCounts.Z);
}

FIntPoint UMBGIStaticDDGIAsset::GetIrradianceAtlasSize() const
{
    return MBGIStaticDDGIAsset::ComputeAtlasSize(GetProbeCount(), GetIrradianceTileOuterSize());
}

FIntPoint UMBGIStaticDDGIAsset::GetDistanceAtlasSize() const
{
    return MBGIStaticDDGIAsset::ComputeAtlasSize(GetProbeCount(), GetDistanceTileOuterSize());
}

int32 UMBGIStaticDDGIAsset::GetExpectedIrradianceTexelCount() const
{
    const FIntPoint Size = GetIrradianceAtlasSize();
    return Size.X * Size.Y;
}

int32 UMBGIStaticDDGIAsset::GetExpectedDistanceTexelCount() const
{
    const FIntPoint Size = GetDistanceAtlasSize();
    return Size.X * Size.Y;
}

int32 UMBGIStaticDDGIAsset::GetExpectedIrradianceByteCount() const
{
    return GetExpectedIrradianceTexelCount() * MBGI_RGBA16F_BYTES_PER_TEXEL;
}

int32 UMBGIStaticDDGIAsset::GetExpectedDistanceByteCount() const
{
    return GetExpectedDistanceTexelCount() * MBGI_RGBA16F_BYTES_PER_TEXEL;
}

bool UMBGIStaticDDGIAsset::ValidateAsset(FText& OutMessage) const
{
    if (AssetVersion != MBGI_STATIC_DDGI_ASSET_VERSION)
    {
        OutMessage = FText::FromString(TEXT("DDGI asset was baked with an older format. Re-bake required."));
        return false;
    }

    if (ProbeCounts.X <= 0 || ProbeCounts.Y <= 0 || ProbeCounts.Z <= 0)
    {
        OutMessage = FText::FromString(TEXT("DDGI asset has invalid ProbeCounts. Re-bake required."));
        return false;
    }

    if (VolumeLocalExtent.GetMin() <= 0.0)
    {
        OutMessage = FText::FromString(TEXT("DDGI asset has invalid VolumeLocalExtent. Re-bake required."));
        return false;
    }

    if (IrradianceOctSize < 4 || DistanceOctSize < 4)
    {
        OutMessage = FText::FromString(TEXT("DDGI asset has invalid octahedral atlas sizes. Re-bake required."));
        return false;
    }

    const int32 ExpectedIrradiance = GetExpectedIrradianceByteCount();
    const int32 ExpectedDistance = GetExpectedDistanceByteCount();
    for (int32 StateIndex = 0; StateIndex < States.Num(); ++StateIndex)
    {
        const FMBGIDDGIState& State = States[StateIndex];
        if (!State.HasData())
        {
            continue;
        }

        if (State.IrradianceData.Num() != ExpectedIrradiance || State.DistanceData.Num() != ExpectedDistance)
        {
            OutMessage = FText::FromString(FString::Printf(
                TEXT("DDGI state %d has mismatched atlas data size. Re-bake required."),
                StateIndex));
            return false;
        }
    }

    OutMessage = FText::FromString(TEXT("DDGI asset is valid."));
    return true;
}

const FMBGIDDGIState* UMBGIStaticDDGIAsset::GetState(int32 Index) const
{
    return States.IsValidIndex(Index) ? &States[Index] : nullptr;
}

FMBGIDDGIState* UMBGIStaticDDGIAsset::GetMutableState(int32 Index)
{
    return States.IsValidIndex(Index) ? &States[Index] : nullptr;
}

int32 UMBGIStaticDDGIAsset::EnsureState(int32 Index, FName DefaultName)
{
    if (Index < 0)
    {
        Index = States.Num();
    }

    while (States.Num() <= Index)
    {
        FMBGIDDGIState NewState;
        NewState.StateName = FName(*FString::Printf(TEXT("State_%02d"), States.Num()));
        States.Add(MoveTemp(NewState));
    }

    if (States[Index].StateName.IsNone())
    {
        States[Index].StateName = DefaultName;
    }

    return Index;
}

void UMBGIStaticDDGIAsset::UpdateCombinedDataHash()
{
    uint32 Hash = 2166136261u;
    for (const FMBGIDDGIState& State : States)
    {
        Hash = FCrc::MemCrc32(&State.DataHash, sizeof(State.DataHash), Hash);
    }
    DataHash = Hash;
    AssetVersion = MBGI_STATIC_DDGI_ASSET_VERSION;
    EngineVersion = FEngineVersion::Current().ToString();
}
