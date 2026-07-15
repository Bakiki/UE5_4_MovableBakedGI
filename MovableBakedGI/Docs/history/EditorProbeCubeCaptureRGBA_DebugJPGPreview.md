# Editor Probe Cube Capture RGBA - Debug JPG Preview

Debug JPG export is editor-only validation output for the tick-sliced SceneCaptureCube backend.

- The bake still uses HDR/RGBA16F cube face readback for RayData.
- The JPG is only an 8-bit tonemapped preview.
- Each exported probe JPG is now a stitched equirectangular / lat-long panorama, not a 3x2 cube-face contact sheet.
- Default debug export can write every probe when `ProbeCaptureDebugJPGMaxCount == 0` and `ProbeCaptureDebugJPGEveryNthProbe == 1`.

Output path:

`Saved/MovableBakedGI/ProbeCaptureDebug/<Asset>_State_##_<timestamp>/Probe_000000_X..._Y..._Z..._LatLong_RGB8.jpg`
