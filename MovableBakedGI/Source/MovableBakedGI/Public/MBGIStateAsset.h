#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "MBGIStaticDDGIAsset.h"
#include "MBGIStateAsset.generated.h"

/**
 * One baked Static DDGI lighting state as a standalone, draggable asset. Create these (or let a bake create
 * one automatically) and drag them into a UMBGIStaticDDGIAsset's "State Assets" list; the volume selects
 * among them by State A / State B index. Self-describing: the state name and bake metadata (grid, transform,
 * time, ray/bounce counts) show on the asset, while the large octahedral atlases are stored but hidden from
 * the details panel. The layout the state must match (probe grid, extent, oct sizes) still lives on the
 * owning UMBGIStaticDDGIAsset; BakedProbeCounts guards against mixing states baked at a different grid.
 */
UCLASS(BlueprintType)
class MOVABLEBAKEDGI_API UMBGIStateAsset : public UDataAsset
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI State", meta=(ShowOnlyInnerProperties))
    FMBGIDDGIState State;

    bool HasData() const { return State.HasData(); }
};
