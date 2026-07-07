#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MovableBakedGIVolumeActor.generated.h"

class UBoxComponent;
struct FPropertyChangedEvent;
class UMovableBakedGIVolumeComponent;

UCLASS()
class MOVABLEBAKEDGI_API AMovableBakedGIVolumeActor : public AActor
{
    GENERATED_BODY()

public:
    AMovableBakedGIVolumeActor();

    virtual void OnConstruction(const FTransform& Transform) override;

#if WITH_EDITOR
    virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Static DDGI")
    TObjectPtr<UMovableBakedGIVolumeComponent> GIVolume;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Static DDGI")
    TObjectPtr<UBoxComponent> BoundsPreview;

    UFUNCTION(BlueprintCallable, Category="Static DDGI")
    void UpdateBoundsPreview();
};
