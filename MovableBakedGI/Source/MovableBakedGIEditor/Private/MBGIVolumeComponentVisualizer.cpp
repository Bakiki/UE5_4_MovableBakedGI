#include "MBGIVolumeComponentVisualizer.h"

#include "Editor.h"
#include "HitProxies.h"
#include "InputCoreTypes.h"
#include "MBGIStaticDDGIAsset.h"
#include "MovableBakedGIVolumeActor.h"
#include "MovableBakedGIVolumeComponent.h"
#include "SceneManagement.h"
#include "UnrealClient.h"

IMPLEMENT_HIT_PROXY(HMBGIVolumeHandleProxy, HComponentVisProxy);

namespace MBGIVolumeVisualizer
{
    static constexpr double MinExtentCm = 10.0;
    static constexpr float HandlePointSize = 12.0f;
}

UActorComponent* FMBGIVolumeComponentVisualizer::GetEditedComponent() const
{
    return EditedComponent.Get();
}

void FMBGIVolumeComponentVisualizer::DrawVisualization(const UActorComponent* Component, const FSceneView* View, FPrimitiveDrawInterface* PDI)
{
    const UMovableBakedGIVolumeComponent* Comp = Cast<UMovableBakedGIVolumeComponent>(Component);
    if (!Comp || !Comp->DDGIAsset)
    {
        return;
    }

    const FVector Extent = Comp->DDGIAsset->VolumeLocalExtent.ComponentMax(FVector(MBGIVolumeVisualizer::MinExtentCm));
    const FTransform ComponentTransform = Comp->GetComponentTransform();

    // Draggable face handles: one per +/- axis. The bounds-preview box already draws the wire box
    // (kept in sync during drags), so the visualizer only adds the interactive handles.
    for (int32 Axis = 0; Axis < 3; ++Axis)
    {
        for (int32 SignIndex = 0; SignIndex < 2; ++SignIndex)
        {
            const float Sign = (SignIndex == 0) ? 1.0f : -1.0f;

            FVector LocalPos = FVector::ZeroVector;
            LocalPos[Axis] = Sign * Extent[Axis];
            const FVector WorldPos = ComponentTransform.TransformPosition(LocalPos);

            const bool bSelected = (Axis == SelectedAxis && FMath::IsNearlyEqual(Sign, SelectedSign));
            const FLinearColor HandleColor = bSelected ? FLinearColor::White : FLinearColor(1.0f, 0.85f, 0.1f);

            PDI->SetHitProxy(new HMBGIVolumeHandleProxy(Comp, Axis, Sign));
            PDI->DrawPoint(WorldPos, HandleColor, MBGIVolumeVisualizer::HandlePointSize, SDPG_Foreground);
            PDI->SetHitProxy(nullptr);
        }
    }
}

bool FMBGIVolumeComponentVisualizer::VisProxyHandleClick(FEditorViewportClient* InViewportClient, HComponentVisProxy* VisProxy, const FViewportClick& Click)
{
    if (VisProxy && VisProxy->IsA(HMBGIVolumeHandleProxy::StaticGetType()))
    {
        const HMBGIVolumeHandleProxy* Handle = static_cast<HMBGIVolumeHandleProxy*>(VisProxy);
        UActorComponent* RawComponent = const_cast<UActorComponent*>(Handle->Component.Get());
        EditedComponent = Cast<UMovableBakedGIVolumeComponent>(RawComponent);
        SelectedAxis = Handle->AxisIndex;
        SelectedSign = Handle->Sign;
        return EditedComponent.IsValid();
    }

    return false;
}

bool FMBGIVolumeComponentVisualizer::HandleInputKey(FEditorViewportClient* ViewportClient, FViewport* Viewport, FKey Key, EInputEvent Event)
{
    // The editor only fires VisProxyHandleClick on mouse-UP, so on a click-drag the handle isn't selected yet
    // and the transform widget isn't on it -> the drag becomes a marquee/actor select. Select the handle on the
    // mouse-PRESS instead, so the widget is already positioned on it and a single click-drag moves the face.
    if (Key == EKeys::LeftMouseButton && Event == IE_Pressed && Viewport)
    {
        HHitProxy* HitProxy = Viewport->GetHitProxy(Viewport->GetMouseX(), Viewport->GetMouseY());
        if (HitProxy && HitProxy->IsA(HMBGIVolumeHandleProxy::StaticGetType()))
        {
            const HMBGIVolumeHandleProxy* Handle = static_cast<HMBGIVolumeHandleProxy*>(HitProxy);
            EditedComponent = Cast<UMovableBakedGIVolumeComponent>(const_cast<UActorComponent*>(Handle->Component.Get()));
            SelectedAxis = Handle->AxisIndex;
            SelectedSign = Handle->Sign;
            // Refresh now so the transform widget is drawn on the handle this frame (GetWidgetLocation returns it
            // immediately), letting the editor grab it on the first drag instead of after a redraw or two.
            if (ViewportClient)
            {
                ViewportClient->Invalidate();
            }
            // Return false: don't consume, so the editor proceeds to grab the widget we just positioned.
        }
    }

    return false;
}

bool FMBGIVolumeComponentVisualizer::GetWidgetLocation(const FEditorViewportClient* ViewportClient, FVector& OutLocation) const
{
    const UMovableBakedGIVolumeComponent* Comp = EditedComponent.Get();
    if (!Comp || !Comp->DDGIAsset || SelectedAxis == INDEX_NONE)
    {
        return false;
    }

    const FVector Extent = Comp->DDGIAsset->VolumeLocalExtent.ComponentMax(FVector(MBGIVolumeVisualizer::MinExtentCm));
    FVector LocalPos = FVector::ZeroVector;
    LocalPos[SelectedAxis] = SelectedSign * Extent[SelectedAxis];
    OutLocation = Comp->GetComponentTransform().TransformPosition(LocalPos);
    return true;
}

bool FMBGIVolumeComponentVisualizer::HandleInputDelta(FEditorViewportClient* ViewportClient, FViewport* Viewport, FVector& DeltaTranslate, FRotator& DeltaRotate, FVector& DeltaScale)
{
    UMovableBakedGIVolumeComponent* Comp = EditedComponent.Get();
    if (!Comp || !Comp->DDGIAsset || SelectedAxis == INDEX_NONE)
    {
        return false;
    }

    if (DeltaTranslate.IsNearlyZero())
    {
        return true;
    }

    UMBGIStaticDDGIAsset* Asset = Comp->DDGIAsset;
    const FTransform ComponentTransform = Comp->GetComponentTransform();

    // Project the world-space drag onto the outward face normal, then convert to local (pre-scale)
    // centimeters so the extent tracks the handle regardless of actor rotation/scale.
    FVector AxisLocal = FVector::ZeroVector;
    AxisLocal[SelectedAxis] = SelectedSign;
    const FVector OutwardWorld = ComponentTransform.TransformVectorNoScale(AxisLocal).GetSafeNormal();
    const double WorldDelta = FVector::DotProduct(DeltaTranslate, OutwardWorld);
    const double AxisScale = FMath::Max<double>(KINDA_SMALL_NUMBER, FMath::Abs(ComponentTransform.GetScale3D()[SelectedAxis]));
    const double LocalDelta = WorldDelta / AxisScale;

    // HandleInputDelta fires many times per mouse move, so the per-delta path must stay cheap.
    // The pre-drag asset/actor state is already captured for undo in TrackingStarted (no Modify() here),
    // and the expensive probe-sphere proxy rebuild (RefreshViewportDebugProxy -> CreateSceneProxy
    // decodes up to thousands of probe markers) is deferred to TrackingStopped. Live updates are
    // limited to the extent, the actor location, the lightweight bounds box, and the transform push.

    // Face move: the dragged face follows the cursor while the opposite face stays put. That means the
    // half-extent grows by half the face movement, and the box centre shifts by the other half toward the
    // dragged face. Clamping to MinExtent still keeps the opposite face fixed (the centre shift tracks the
    // actual extent change, not the requested one).
    const double OldExtent = Asset->VolumeLocalExtent[SelectedAxis];
    const double NewExtentAxis = FMath::Max<double>(MBGIVolumeVisualizer::MinExtentCm, OldExtent + LocalDelta * 0.5);
    const double ExtentChangeLocal = NewExtentAxis - OldExtent;

    FVector NewExtent = Asset->VolumeLocalExtent;
    NewExtent[SelectedAxis] = NewExtentAxis;
    Asset->VolumeLocalExtent = NewExtent;

    // Shift the actor along the outward face normal by the (scaled) extent change so the opposite face is fixed.
    const FVector WorldCentreShift = OutwardWorld * (ExtentChangeLocal * AxisScale);
    if (AActor* Owner = Comp->GetOwner())
    {
        Owner->AddActorWorldOffset(WorldCentreShift, /*bSweep*/ false, nullptr, ETeleportType::TeleportPhysics);
    }

    if (AMovableBakedGIVolumeActor* VolumeOwner = Cast<AMovableBakedGIVolumeActor>(Comp->GetOwner()))
    {
        VolumeOwner->UpdateBoundsPreview();
    }
    Comp->QueueRenderStateUpdate(false);
    return true;
}

void FMBGIVolumeComponentVisualizer::TrackingStarted(FEditorViewportClient* InViewportClient)
{
    if (SelectedAxis == INDEX_NONE || bHasTransaction || !GEditor)
    {
        return;
    }

    GEditor->BeginTransaction(NSLOCTEXT("MBGI", "ResizeDDGIVolume", "Resize Static DDGI Volume"));
    bHasTransaction = true;

    if (UMovableBakedGIVolumeComponent* Comp = EditedComponent.Get())
    {
        if (Comp->DDGIAsset)
        {
            Comp->DDGIAsset->Modify();
        }
        // Face-move keeps the opposite face fixed by shifting the actor as the extent changes, so the actor
        // transform must be captured for undo too.
        if (AActor* Owner = Comp->GetOwner())
        {
            Owner->Modify();
            if (USceneComponent* Root = Owner->GetRootComponent())
            {
                Root->Modify();
            }
        }
    }
}

void FMBGIVolumeComponentVisualizer::TrackingStopped(FEditorViewportClient* InViewportClient, bool bInDidMove)
{
    if (!bHasTransaction || !GEditor)
    {
        return;
    }

    GEditor->EndTransaction();
    bHasTransaction = false;

    if (UMovableBakedGIVolumeComponent* Comp = EditedComponent.Get())
    {
        // Deferred heavy refresh: rebuild the probe-sphere debug proxy once, now that the drag ended.
        Comp->RefreshViewportDebugProxy();
        Comp->QueueRenderStateUpdate(false);
        if (Comp->DDGIAsset)
        {
            Comp->DDGIAsset->MarkPackageDirty();
        }
    }
}

void FMBGIVolumeComponentVisualizer::EndEditing()
{
    EditedComponent = nullptr;
    SelectedAxis = INDEX_NONE;
    SelectedSign = 1.0f;
}
