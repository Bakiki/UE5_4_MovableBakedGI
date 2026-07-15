# CLAUDE.md — MovableBakedGI

Guidance for working in this plugin. Read `Docs/ARCHITECTURE_AND_PLAN.md` for the full design
and the phased plan; this file is the quick operational reference.

## What this is

A **self-contained UE 5.4 plugin** providing **prebaked Static DDGI** (Dynamic Diffuse Global
Illumination) for **VR**. Probes are baked offline (hardware ray-traced) into a `UDataAsset`;
at runtime the plugin uploads probe atlases to the GPU **once** and composites diffuse indirect
light into SceneColor via a `FSceneViewExtension`. **No runtime ray tracing. No per-frame probe
updates. No engine-source modification.**

## Build & verify

- **Build:** open `Baker.sln` in **Visual Studio** and build (the user's workflow). The `.sln`
  is git-ignored and regenerated from `Baker.uproject` (right-click → *Generate Visual Studio
  project files*) — do not expect it in git.
- **Verify a runtime change:** launch the editor, set project **GI method = None** (the plugin's
  SceneViewExtension is the indirect-diffuse source — it does **not** use
  `r.DynamicGlobalIlluminationMethod`), place an `AMBGIVolumeActor`, assign/bake a DDGI asset,
  and confirm in-viewport. For lighting-critical work, preview in stereo/VR.
- **Debug cvars:** `r.MovableBakedGI.*` (Enable, Debug, DebugProbes, ProfileLog…). The apply
  pass shows up in `ProfileGPU` / RDG as `MovableBakedGI.Apply`.
- Work in **small, git-committed steps** (repo root is `E:/Projekte/VRProject/Baker`, branch
  `main`). Every phase in the plan is its own buildable commit.

## Module boundaries (do not cross)

- **`MovableBakedGI` (Runtime)** ships in the packaged game. It may depend on `Core CoreUObject
  Engine RenderCore RHI Renderer Projects`. It must **NOT** include `Renderer/Private` headers,
  must **NOT** reference editor-only types, and must compile against a **binary** engine.
- **`MovableBakedGIEditor` (Editor)** does the baking; it is never shipped. Baking lives behind
  the `IMBGIBakeBackend` interface — add a new baker by implementing that interface, not by
  editing the runtime.
- The `UMBGIStaticDDGIAsset` is the **only contract** between editor (produces) and runtime
  (consumes). Change it in one place; update both producer and consumer.

## UE 5.4 facts verified against local engine source (`E:/UE5/UE_5.4/Engine/Source`)

- **Runtime injection = `FSceneViewExtensionBase`**, hook
  `PrePostProcessPass_RenderThread(FRDGBuilder&, const FSceneView&, const FPostProcessingInputs&)`
  (`Engine/Public/SceneViewExtension.h:176`). `Inputs.SceneTextures` gives GBufferA (normal),
  GBufferC (base color), SceneDepthZ; SceneColor is HDR pre-tonemap → additively composite.
  `FPostProcessingInputs` is in `Renderer/Internal/PostProcess/PostProcessInputs.h` (Internal =
  ships with binary engines). Fully-public fallback: `PostRenderBasePassDeferred_RenderThread`.
- **Do NOT use** `FGlobalIlluminationPluginDelegates::RenderDiffuseIndirectLight` — it is
  `Renderer/Private` (`DeferredShadingRenderer.h:259`) and takes `FViewInfo`, forcing a source
  engine. (The old code used it; we migrated off it. It also hardcoded Plugin cvar = `3` while
  the engine enum order puts Plugin at `4` — irrelevant now that we don't use that path.)
- **DXR baker = public RHI ray tracing**: `RHICmdList.RayTraceDispatch(...)`,
  `BuildAccelerationStructure(s)(...)` (`RHI/Public/RHICommandList.h`). Build **baker-owned**
  BLAS/TLAS from static-mesh geometry; never touch the renderer's scene TLAS.

## DDGI conventions (keep consistent across baker, shader, debug)

- Octahedral atlases: **irradiance 8×8**, **distance 16×16**, each tile has a **1-texel border**
  (outer = oct+2) copied for correct bilinear wrap. RGBA16F, one bordered tile per probe, row-major.
- Distance atlas channels: R=mean/MaxDist, G=mean²/MaxDist², B=hit ratio.
- Runtime sampler (in `MBGICommon.ush`): trilinear × wrap-shading × **Chebyshev (variance)
  visibility** × small-weight crush. Irradiance is already cosine-integrated at bake time — the
  shader does **not** re-apply a 2π factor.
- **Sky is separable**: irradiance is bounce-only; per-probe `skyVis` scales a runtime sky term
  (`E = E_bounce + SkyIntensity·skyVis·SkyColor`). Never bake unremovable sky into irradiance.
- **VR invariants**: sample in **world/volume space** (identical for both eyes); use **normal
  bias**, not view bias (view bias diverges per-eye). Leak-freeness is mandatory (Chebyshev +
  baked relocation + classification + sky masking on by default).

## Threading & RDG rules

- Game → render thread via `ENQUEUE_RENDER_COMMAND`; capture state **by value**. Render-thread
  state (volume atlases, params) is keyed by `VolumeId` and mutated only on the render thread.
- All GPU work is RDG passes on the passed `FRDGBuilder`. Upload probe atlases **once** (on
  register/bake-complete), never per-frame. Register uploaded textures as RDG external textures.

## Conventions

- New public types/prefixes: `MBGI` / `FMBGI` / `UMBGI` / `AMBGI`. Public API in `Public/`,
  everything else in `Private/`. Expose runtime tunables as `UPROPERTY(EditAnywhere)` with a
  `Static DDGI|…` category so extending = adding a field.
- One source of truth for the version string (bump it in the `.uplugin`; the asset mirrors it).
- Match the surrounding file's style (indentation, `UE_LOG` categories, comment density).
