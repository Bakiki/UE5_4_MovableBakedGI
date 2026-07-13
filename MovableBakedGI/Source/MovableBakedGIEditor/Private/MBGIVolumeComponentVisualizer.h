#pragma once

#include "CoreMinimal.h"
#include "ComponentVisualizer.h"

class UMovableBakedGIVolumeComponent;

/** Hit proxy for one draggable face handle of the DDGI volume box (one per +/- axis). */
struct HMBGIVolumeHandleProxy : public HComponentVisProxy
{
    DECLARE_HIT_PROXY();

    HMBGIVolumeHandleProxy(const UActorComponent* InComponent, int32 InAxisIndex, float InSign)
        : HComponentVisProxy(InComponent, HPP_UI)
        , AxisIndex(InAxisIndex)
        , Sign(InSign)
    {
    }

    /** 0 = X, 1 = Y, 2 = Z. */
    int32 AxisIndex;
    /** +1 for the positive face, -1 for the negative face. */
    float Sign;
};

/**
 * Editor-only visualizer that draws draggable face handles on AMovableBakedGIVolumeActor's box.
 * Dragging a handle is a one-sided face move: the dragged face follows the cursor while the opposite
 * face stays fixed (the DDGI asset's VolumeLocalExtent grows by half the drag and the actor shifts by the
 * other half). VolumeLocalExtent is the single source of truth for the bake region and runtime mapping.
 */
class FMBGIVolumeComponentVisualizer final : public FComponentVisualizer
{
public:
    virtual void DrawVisualization(const UActorComponent* Component, const FSceneView* View, FPrimitiveDrawInterface* PDI) override;
    virtual bool VisProxyHandleClick(FEditorViewportClient* InViewportClient, HComponentVisProxy* VisProxy, const FViewportClick& Click) override;
    virtual bool HandleInputKey(FEditorViewportClient* ViewportClient, FViewport* Viewport, FKey Key, EInputEvent Event) override;
    virtual bool GetWidgetLocation(const FEditorViewportClient* ViewportClient, FVector& OutLocation) const override;
    virtual bool HandleInputDelta(FEditorViewportClient* ViewportClient, FViewport* Viewport, FVector& DeltaTranslate, FRotator& DeltaRotate, FVector& DeltaScale) override;
    virtual void TrackingStarted(FEditorViewportClient* InViewportClient) override;
    virtual void TrackingStopped(FEditorViewportClient* InViewportClient, bool bInDidMove) override;
    virtual void EndEditing() override;
    virtual UActorComponent* GetEditedComponent() const override;

private:
    TWeakObjectPtr<UMovableBakedGIVolumeComponent> EditedComponent;
    int32 SelectedAxis = INDEX_NONE;
    float SelectedSign = 1.0f;
    bool bHasTransaction = false;
};
