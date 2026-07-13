# Editor Path-Traced Probe Cube Capture RGBA Backend (from clean fix33)

This backend is built directly from `MovableBakedGI_static_ddgi_rewrite_ue54_fix33_rtxgi_probe_update.zip`.
It does not use the discarded external GPU baker, renderer DXR plugin path, or fix34-fix37 patches.

This revision keeps `SceneCaptureCube`, but resets the capture component per probe and disables persistent capture ViewState so PathTracing/SceneCapture resources are not carried through the whole bake.

## Purpose

The backend captures one small shared `TextureRenderTargetCube`, with a fresh `SceneCaptureCube` component per probe in the editor and converts the captured RGBA pixels to the existing fix33 RTXGI-style ray-data update:

```text
SceneCaptureCube
→ PathTracing show flag enabled when requested
→ RGBA float cube render target
→ RGB = HDR scene color / radiance
→ A   = scene depth
→ RayData
→ fix33 IrradianceUpdate
→ fix33 DistanceUpdate
→ Static DDGI DataAsset
```

## Strict one-probe transaction + per-probe capture reset

The bake intentionally does not queue thousands of probe renders at once and it does not reuse one persistent SceneCaptureCube component across all probes:

```text
Probe N:
  spawn transient SceneCaptureCube component
  assign one shared small cube render target
  run exactly 1 capture iteration while UE 5.4 persistent PathTracing accumulation is disabled
  flush/wait
  read all 6 cube faces in one render command
  detach texture target
  unregister/destroy capture component and actor
  flush/wait
  build RayData
  integrate this probe into Irradiance/Distance atlases
  clear temporary per-probe buffers
Probe N+1 starts only after Probe N is complete
```

## Settings

- `ProbeCaptureCubeResolution`: face resolution. Clamped to `4..16`; default `8`. `16` means `16 * 16 * 6 = 1536` ray directions/probe.
- `bProbeCaptureUsePathTracing`: enables the UE SceneCapture PathTracing show flag.
- `ProbeCaptureSamplesPerProbe`: UI/request value clamped to `1..4`, but the current safe UE 5.4 path forces the effective value to `1`. Multi-sample PathTracing accumulation requires persistent ViewState and is disabled until validated without VRAM growth/OOM.
- `bProbeCaptureCorrectViewDepthToRayDistance`: converts view-depth in alpha to ray-length per cube pixel.
- `ProbeCaptureMissDepthThresholdCm`: alpha/depth values above this are treated as miss/sky.
- `ProbeCaptureRadianceScale`: optional RGB multiplier.

## Runtime

Runtime remains unchanged:

```text
UMBGIStaticDDGIAsset
→ transient runtime atlas textures
→ plugin GI pass samples DDGI
```

No runtime ray tracing, no runtime capture, no external worker, no persistent VolumeTexture assets.
