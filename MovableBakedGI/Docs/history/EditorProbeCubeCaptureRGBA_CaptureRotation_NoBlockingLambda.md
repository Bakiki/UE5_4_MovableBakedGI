# Editor Probe Cube Capture RGBA - Capture Rotation / No Blocking SceneCapture Lambda

This patch keeps the tick-sliced SceneCaptureCube bake path and adds the UE 5.4 cube capture rotation fix.

## Changes

- Enables `USceneCaptureComponentCube::bCaptureRotation` for the shared probe capture component.
- Applies one stable capture rotation from the baked volume transform to the capture actor/component.
- Rotates cube-face ray directions and face-forward vectors with the same capture rotation before creating DDGI RayData.
- Keeps PathTracing tick-sampled, not blocking.
- Removes the obsolete unused blocking all-probes SceneCapture lambda from `BakeState()` so the active SceneCapture path is only the class-based tick session.

## Why

UE 5.4 SceneCaptureCube + PathTracing needs capture rotation enabled to keep a stable ray tracing view basis. Without it, the path-traced cube capture can differ from the expected viewport/reference result.

