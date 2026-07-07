# MovableBakedGI — Static DDGI UE 5.4 Rewrite

Phase-A cleanup state.

Active runtime path:
- DataAsset-based Static DDGI (`UMBGIStaticDDGIAsset`)
- transient runtime GPU atlases
- plugin GI renderer path for UE 5.4 (`r.DynamicGlobalIlluminationMethod=3`)
- no generated `UVolumeTexture` assets
- no runtime ray tracing

Active bake path in this cleanup build:
- `CPU Reference Scene Trace` only

Blocked/removed from active path:
- SceneCapture GI bake
- PathTracer SceneCapture bake
- experimental ViewExtension/RDG/TLAS DXR bake code from fix25-fix27
- fake fallback from DXR to CPU/SceneCapture

`Editor DXR Ray Tracing` remains in the settings UI only as the production target. Pressing it fails explicitly until the UE 5.4 DXR adapter is implemented against validated UE 5.4 API.

Config for UE 5.4:

```ini
[/Script/Engine.RendererSettings]
r.DynamicGlobalIlluminationMethod=3
r.MovableBakedGI.Enable=1
r.MovableBakedGI.RequirePluginGI=1
```


## fix29 Phase-A DXR Baker cleanup gate

This version is a Phase-A gate patch, not another experimental DXR mini-patch.

Active behavior:

- Runtime Static DDGI remains DataAsset-only.
- CPU Reference Scene Trace remains the only active bake backend.
- Editor DXR Ray Tracing remains visible as the production target but fails explicitly until the UE 5.4 local RHI/DXR audit has been run and the adapter is implemented against those exact signatures.
- SceneCapture, PathTracer capture, renderer-private ViewExtension/TLAS experiments, and fake fallbacks are not active.

Before implementing the next DXR adapter, run:

```powershell
MovableBakedGI/Tools/UE54_DXR_API_Audit.ps1 -UE "E:\UE5\UE_5.4\Engine\Source"
```

The DXR implementation must use baker-owned acceleration structures or a locally validated UE 5.4 path. It must not copy UE 5.7/5.8 examples without signature checks.

## fix30 / Phase A.1

CPU Reference Scene Trace bake is now parallelized per probe and uses deterministic per-texel random streams. This is a performance cleanup for the active reference backend only. It does not reintroduce SceneCapture, PathTracer capture, or unvalidated Renderer/TLAS DXR code.

New settings in `MBGIDDGIBakeSettings`:

- `bParallelCpuBake`
- `ParallelProbeThreshold`

See `Docs/PhaseA1_CPU_Reference_Bake_Performance.md`.

## fix31 Phase A.2 Bake Quality + Validation

The CPU reference bake now includes deterministic low-discrepancy irradiance sampling, bake-time firefly luminance clamping, atlas validation, Output Log bake statistics, and optional JSON stats export to `Saved/MovableBakedGI/`. This is not a SceneCapture or PathTracer path and does not add runtime ray tracing.

## fix32 / Phase A.3

CPU Reference Bake now uses probe-level full-sphere Hammersley sampling for irradiance and cosine splats samples into the octahedral irradiance atlas. This replaces the previous per-octa-texel ray clusters that produced star-shaped artefacts. Old bakes must be regenerated.

## Runtime Profiling

This build adds GPU/CPU profiling markers for the runtime GI pass.

Commands:

```text
ProfileGPU
stat gpu
stat MovableBakedGI
r.MovableBakedGI.Enable 0/1
r.MovableBakedGI.ProfileLog 0/1
```

The important GPU event is `MovableBakedGI.Apply`.

## Runtime Profiling Compile Fix

UE 5.4 plugin build fix: removed the non-portable `ProfilingDebugging/GPUProfiler.h` include and the GPU-stat macro dependency. Use `ProfileGPU` and the RDG event `MovableBakedGI.Apply` for GPU timing, plus `stat MovableBakedGI` for CPU counters.
