#include "MBGIStaticDDGIAsset.h"

#include "MBGIStateAsset.h"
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
    return StateAssets.IsValidIndex(Index) && StateAssets[Index] && StateAssets[Index]->State.HasData();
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

    // Expected atlas byte counts are format-dependent (a state may be block-compressed), so compute them per
    // state from its stored format rather than assuming uncompressed RGBA16F.
    const FIntPoint IrradianceAtlasSize = GetIrradianceAtlasSize();
    const FIntPoint DistanceAtlasSize = GetDistanceAtlasSize();
    for (int32 StateIndex = 0; StateIndex < StateAssets.Num(); ++StateIndex)
    {
        const UMBGIStateAsset* StateAsset = StateAssets[StateIndex];
        if (!StateAsset || !StateAsset->State.HasData())
        {
            continue;
        }

        const FMBGIDDGIState& State = StateAsset->State;
        const int64 ExpectedIrradiance = MBGIExpectedAtlasByteCount(IrradianceAtlasSize, State.IrradianceFormat);
        const int64 ExpectedDistance = MBGIExpectedAtlasByteCount(DistanceAtlasSize, State.DistanceFormat);
        if ((int64)State.IrradianceData.Num() != ExpectedIrradiance || (int64)State.DistanceData.Num() != ExpectedDistance)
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
    return (StateAssets.IsValidIndex(Index) && StateAssets[Index]) ? &StateAssets[Index]->State : nullptr;
}

FMBGIDDGIState* UMBGIStaticDDGIAsset::GetMutableState(int32 Index)
{
    return (StateAssets.IsValidIndex(Index) && StateAssets[Index]) ? &StateAssets[Index]->State : nullptr;
}

void UMBGIStaticDDGIAsset::UpdateCombinedDataHash()
{
    uint32 Hash = 2166136261u;
    for (const TObjectPtr<UMBGIStateAsset>& StateAsset : StateAssets)
    {
        if (StateAsset)
        {
            Hash = FCrc::MemCrc32(&StateAsset->State.DataHash, sizeof(StateAsset->State.DataHash), Hash);
        }
    }
    DataHash = Hash;
    AssetVersion = MBGI_STATIC_DDGI_ASSET_VERSION;
    EngineVersion = FEngineVersion::Current().ToString();
}
