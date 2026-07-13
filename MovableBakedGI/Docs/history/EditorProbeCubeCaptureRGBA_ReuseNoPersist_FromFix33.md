# MovableBakedGI - Editor Probe Cube Capture RGBA Reuse No-Persist

Base: `MovableBakedGI_static_ddgi_rewrite_ue54_fix33_rtxgi_probe_update.zip`.

This backend keeps the fix33 DDGI update pipeline and replaces only the ray-data source with an editor-only `SceneCaptureCube` RGBA capture:

- RGB = HDR scene color / radiance.
- A = scene depth, converted from view depth to ray distance per cube pixel.
- One `TextureRenderTargetCube` is reused for the full bake.
- One `SceneCaptureCube` component is reused for the full bake.
- `bAlwaysPersistRenderingState` is always false.
- Effective samples per probe are forced to one until a UE 5.4-safe PathTracing accumulation path is validated.

The previous per-probe reset variant created/destroyed a SceneCapture component for every probe. On D3D12 that can repeatedly allocate explicit descriptor heaps. This variant avoids that descriptor heap churn.
