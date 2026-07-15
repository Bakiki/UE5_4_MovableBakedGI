# Editor Probe Cube Capture RGBA - Single Target Immediate Readback

Base: `MovableBakedGI_static_ddgi_rewrite_ue54_fix33_rtxgi_probe_update.zip`.

This backend keeps SceneCapture but avoids per-probe render resource churn:

- One transient `UTextureRenderTargetCube` is created at bake start.
- One transient `USceneCaptureComponentCube` is created and registered at bake start.
- Per probe, the component is moved to the probe world position.
- `CaptureScene()` overwrites the shared cube render target.
- All six cube faces are read immediately before the component moves to the next probe.
- RayData is built from the copied face buffers and integrated into the existing fix33 DDGI probe update.
- The capture component and render target are released once at bake end.

PathTracing remains hard-disabled in this safe backend. UE 5.4 D3D12 descriptor heap failures were observed when using PathTracing through SceneCaptureCube, independent of the tiny cube render-target size.

Important invariant:

```text
Capture probe N -> Flush -> Read 6 faces -> Build RayData/UpdateProbe -> Move to probe N+1
```

Never queue multiple probe captures before reading the shared target; it would only contain the most recent probe.
