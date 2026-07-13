#include "MovableBakedGIVolumeActor.h"

#include "Components/BoxComponent.h"
#include "MBGIStaticDDGIAsset.h"
#include "MovableBakedGIVolumeComponent.h"

AMovableBakedGIVolumeActor::AMovableBakedGIVolumeActor()
{
    GIVolume = CreateDefaultSubobject<UMovableBakedGIVolumeComponent>(TEXT("StaticDDGIVolume"));
    RootComponent = GIVolume;

    BoundsPreview = CreateDefaultSubobject<UBoxComponent>(TEXT("DDGI Bounds Preview"));
    BoundsPreview->SetupAttachment(GIVolume);
    // Match the Movable volume root; a Static child under a Movable parent triggers engine warnings.
    BoundsPreview->SetMobility(EComponentMobility::Movable);
    BoundsPreview->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    BoundsPreview->SetGenerateOverlapEvents(false);
    BoundsPreview->SetHiddenInGame(true);
    BoundsPreview->SetVisibility(true);
    BoundsPreview->bIsEditorOnly = true;
    BoundsPreview->SetCanEverAffectNavigation(false);
}

void AMovableBakedGIVolumeActor::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    UpdateBoundsPreview();
}

#if WITH_EDITOR
void AMovableBakedGIVolumeActor::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
    Super::PostEditChangeProperty(PropertyChangedEvent);
    UpdateBoundsPreview();
}
#endif

void AMovableBakedGIVolumeActor::UpdateBoundsPreview()
{
    if (!BoundsPreview || !GIVolume)
    {
        return;
    }

    const FVector Extent = GIVolume->DDGIAsset ? GIVolume->DDGIAsset->VolumeLocalExtent : FVector(100.0, 100.0, 100.0);
    BoundsPreview->SetBoxExtent(Extent);
    BoundsPreview->SetRelativeLocation(FVector::ZeroVector);
    BoundsPreview->SetRelativeRotation(FRotator::ZeroRotator);
    BoundsPreview->SetRelativeScale3D(FVector::OneVector);
    BoundsPreview->MarkRenderStateDirty();
}
