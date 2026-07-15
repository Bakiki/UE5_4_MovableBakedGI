# MovableBakedGI — Architecture & Implementation Plan

> Target: a **self-contained** UE 5.4 plugin that bakes **Static DDGI** (Dynamic Diffuse
> Global Illumination) offline with a **hardware ray-traced (DXR)** baker and samples it at
> runtime for **VR**, with **no engine-source modification** and no per-frame ray tracing.
>
> Status: planning. This document is the single source of truth; the older `Docs/*Fix*.md`
> notes are historical and will be archived when Phase 0 lands.

---

## 1. Goals & non-goals

**Goals**
1. **Everything in the plugin.** Runtime module compiles against a **binary** engine — no
   `Renderer/Private` includes, no engine patch. (Confirmed feasible, see §3.)
2. **Real DXR baker** using the **public RHI ray-tracing API** with baker-owned
   acceleration structures (no renderer scene TLAS, no private headers).
3. **Movable volume** with a **bounding box** that drives probe layout; moving/rotating the
   actor moves the baked probes (volume-relative sampling, no re-bake for rigid moves).
4. **Skeletal meshes excluded** from GI capture.
5. **Skylight is controllable** — the scene skylight must not over-contribute inside the
   volume. Solved by a **separable sky term** (bake per-probe sky visibility; scale sky at
   runtime).
6. **VR-correct**: stereo-consistent world-space sampling, leak-free (Chebyshev + baked
   relocation/classification), no temporal flicker (frozen bake).
7. **Extensible**: clean module boundaries, a bake-strategy interface, data-asset contract.

**Non-goals**
- No runtime ray tracing / no per-frame probe updates (that is the whole point for VR).
- No glossy/specular GI (DDGI is diffuse-only; specular stays with the engine).
- No infinite scrolling volumes (room-scale, artist-placed volumes only).

---

## 2. Research summary (what drives the design)

Sources: DDGI JCGT 2019 + "Scaling…" 2021; NVIDIA RTXGI SDK; ProjectBorealis RTXGI-UE
plugin; Datta et al. *Adaptive Dynamic GI* (HPG 2022, `Docs/adgi.pdf`); Springer VR-GI 2025.

- **DDGI core** — regular probe grid; each probe stores an **8×8 octahedral irradiance** map
  and a **16×16 octahedral distance** map (mean, mean²), both with a 1-texel gutter for
  bilinear wrap. Runtime sampler = trilinear × wrap-shading × **Chebyshev (variance)
  visibility** × small-weight crush. Irradiance stored γ=5 perceptual encoded.
- **"Adaptive GI" for a *static* bake = precompute** RTXGI-style **probe relocation**
  (nudge probes out of walls) + **classification** (deactivate probes with no nearby
  surface / buried in solids), stored in the asset. From ADGI we additionally borrow the
  **importance heuristics** (proximity to surfaces, local contrast) to steer **more bake
  rays where they matter**, and its **R9G9B8+N log compression** as an optional 4× atlas
  compaction. ADGI's runtime MCMC machinery is *not* applicable (we have no runtime rays).
- **VR** — static/prebaked is the right call: view-independent, shared across both eyes,
  **zero update cost, no temporal flicker**. Leaks are worse in VR → Chebyshev + relocation
  + sky masking are mandatory, on by default. **Sample in world/volume space for both eyes;
  drop the view-bias term** (it diverges per-eye → binocular rivalry).
- **Skylight** enters probes via **miss rays** returning sky radiance; it over-contributes
  when probes see sky through openings or when occlusion is thin, and it **double-counts**
  with UE's own Sky Light at runtime. Fix = **bake sky as a separable term**: store
  bounce-only irradiance + a per-probe **sky-visibility scalar**; composite
  `E = E_bounce + SkyIntensity · skyVis · SkyColor` at runtime (live slider, no re-bake,
  zeroed for enclosed probes).

---

## 3. Engine-integration decision (verified against UE 5.4 source)

The stock **`DynamicGlobalIlluminationMethod = Plugin`** hook
(`FGlobalIlluminationPluginDelegates::RenderDiffuseIndirectLight`) is declared in
`Renderer/Private/DeferredShadingRenderer.h:259` and takes `FViewInfo` — a **private** type.
Using it forces a source-built engine. **We are dropping it.**

**Chosen mechanism: `FSceneViewExtensionBase`** (fully public, `Engine/Public/SceneViewExtension.h`):
- Inject at **`PrePostProcessPass_RenderThread(FRDGBuilder&, const FSceneView&, const FPostProcessingInputs&)`** (`:176`).
  SceneColor is full HDR (post-lighting, pre-tonemap); `Inputs.SceneTextures`
  (`TRDGUniformBufferRef<FSceneTextureUniformParameters>`) exposes **GBufferA (normal),
  GBufferC (base color), SceneDepthZ**. We add `albedo · irradiance / π` into SceneColor.
- `FPostProcessingInputs` is in `Renderer/**Internal**/PostProcess/PostProcessInputs.h` —
  **Internal headers ship with installed engines** and are visible to any module that
  depends on `Renderer`. No `Private`, no engine edit → **builds against a binary engine.**
- Fully-public fallback hook if we ever want to avoid even the Internal include:
  `PostRenderBasePassDeferred_RenderThread(..., FRenderTargetBindingSlots&, TRDGUniformBufferRef<FSceneTextureUniformParameters>)` (`:166`).
- Consequence: we no longer need `r.DynamicGlobalIlluminationMethod` at all (this also
  sidesteps the latent Plugin=3-vs-4 enum bug in the current code). Set GI method = **None**
  (Lumen off) and let the SVE be the sole diffuse-indirect contributor.

**DXR baker mechanism: public RHI ray tracing** (`RHI/Public/RHICommandList.h`):
`RayTraceDispatch(...)` (`:3952`), `BuildAccelerationStructure(s)(...)` (`:3167-3198`),
`FRayTracingGeometryBuildParams` / `FRayTracingSceneBuildParams` /
`FRayTracingPipelineStateInitializer` / `FRayTracingShaderBindings`. We assemble
**baker-owned BLAS/TLAS** from static-mesh vertex/index buffers and run our own
ray-gen/closest-hit/miss shaders — editor-only, requires DX12 + HW ray tracing at bake time,
but needs **no renderer-private symbols**.

---

## 4. Target architecture

### 4.1 Modules

```
MovableBakedGI/               (Runtime — ships in the packaged VR game)
  deps: Core, CoreUObject, Engine, RenderCore, RHI, Renderer, Projects
  NO Renderer/Private or /Internal *Private* include paths.
MovableBakedGIEditor/         (Editor — not shipped)
  deps: UnrealEd, Slate, SlateCore, PropertyEditor, RenderCore, RHI, RHICore,
        Renderer, ImageWrapper, MeshDescription, StaticMeshDescription, MovableBakedGI
```

### 4.2 Runtime module layout

```
Public/
  MBGITypes.h                 POD render-state + upload payload + enums (shared)
  MBGIStaticDDGIAsset.h       UDataAsset: grid, atlases, per-probe offsets/state/skyVis
  MBGIVolumeComponent.h       UMBGIVolumeComponent : UPrimitiveComponent (movable volume)
  MBGIVolumeActor.h           AMBGIVolumeActor (box handle + component)
  MBGIFunctionLibrary.h       Blueprint API
Private/
  MBGIModule.cpp              startup: shader dir map, register SVE, cvars
  MBGISceneViewExtension.*    FSceneViewExtensionBase: PrePostProcessPass injection
  MBGIProbeResources.*        render-thread volume-state store + GPU atlas upload
  MBGIVolumeComponent.cpp
  MBGIVolumeActor.cpp
  MBGIProbeDebugProxy.*       viewport probe debug spheres (split out of the component)
Shaders/
  MBGICommon.ush              octa (de)code, tile UV, Chebyshev, DDGI sampling kernel
  MBGIApply.usf               fullscreen apply: reconstruct → sample → composite (+ debug)
```

### 4.3 Editor module layout (the extension seam is here)

```
Private/
  MBGIEditorModule.cpp
  MBGIVolumeComponentCustomization.*    bake buttons
  Bake/
    IMBGIBakeBackend.h        interface: Bake(const FMBGIBakeInput&, FMBGIBakeOutput&, FText&)
    MBGIBakeInput.h           backend-agnostic snapshot: geometry, lights, sky, settings
    MBGISceneCollector.*      gather static-mesh triangles (EXCLUDE skeletal) + lights + sky
    MBGIDxrBakeBackend.*      PRODUCTION: baker-owned BLAS/TLAS + RG/CH/MS + accumulation
    MBGICpuBakeBackend.*      REFERENCE/fallback: CPU line-trace (kept for validation)
    MBGIProbePostProcess.*    shared: octa border copy, angular filter, firefly clamp, validate
    MBGIRelocationClassify.*  shared: bake-time probe relocation + classification + skyVis
  BakeShaders/
    MBGIProbeTrace.usf        ray-gen / closest-hit / miss (DXR)
    MBGIProbeUpdate.usf       compute: rays → octahedral irradiance + distance moments
```

**Extension points** (how a future dev extends without touching the core):
- New bake method → implement `IMBGIBakeBackend`, register in an enum/factory.
- New per-probe data → add a channel to the asset + producer (backend) + consumer (`MBGICommon.ush`).
- New runtime control → add a `UPROPERTY` on the volume component (already the pattern).

### 4.4 Data model (`UMBGIStaticDDGIAsset`)

Per grid, per lighting **state**:
- `IrradianceData`   — RGBA16F octahedral atlas, 8×8+border tiles (bounce-only; sky separable).
- `DistanceData`     — RGBA16F octahedral atlas, 16×16+border (mean, mean², hit ratio).
- `ProbeData`        — per-probe: **relocation offset (volume-local)**, **classification
  state** (active/inactive/inside), **sky-visibility scalar** `skyVis∈[0,1]`.
- Metadata: `BakedVolumeTransform`, rays/probe, bounces, seed, hashes, engine/plugin version.
Grid params: `ProbeCounts` (derived from box extent + spacing), `VolumeLocalExtent`,
`ProbeSpacingCm`, `IrradianceOctSize=8`, `DistanceOctSize=16`, `MaxTraceDistanceCm`.
(Optional later: R9G9B8+N log-compressed atlases, gated by a `bCompressAtlases` flag.)

### 4.5 Runtime data flow

```
Component (game thread): box extent + transform + asset → build FMBGIVolumeRenderState
  → ENQUEUE_RENDER_COMMAND → MBGIProbeResources (render thread): upload atlases once,
    key by VolumeId, store WorldToVolume + params.
FSceneViewExtension.PrePostProcessPass_RenderThread(view): pick best volume for the view's
  scene → add one RDG pass (MBGIApply): reconstruct world pos from depth, read normal/albedo,
  transform to volume-local (incl. relocation), sample irradiance+distance, Chebyshev-weighted
  trilinear blend, add E_bounce + SkyIntensity·skyVis·SkyColor, composite albedo·E/π → SceneColor.
```

---

## 5. Concrete fixes for the named requests

| Request | Fix |
|---|---|
| **Movable bounding box, move baked probes** | Actor owns an editable `UBoxComponent` handle; box extent + `ProbeSpacingCm` derive `ProbeCounts`. Sampling is volume-local (`WorldToVolume` already includes rotation+scale) → translating/rotating the actor moves probes for free. Surface a "bake is stale" hint when transform drifts from `BakedVolumeTransform` and geometry isn't part of the moved set. |
| **No GI from skeletal meshes** | `MBGISceneCollector` gathers **static meshes only**; skeletal components are never added to the BLAS (and remain ignored in the CPU reference trace). Documented as unconditional. |
| **Skylight over-contributes in the box** | Bake **bounce-only** irradiance; store per-probe **skyVis** (fraction of rays escaping to sky, 0 for enclosed/inside probes). Runtime composites `E_bounce + SkyIntensity·skyVis·SkyColor`; `SkyIntensity=0` fully removes sky inside the volume. Remove the unconditional ambient-on-hit term and the fragile screen-space `NeutralAmbientReject`/`SkyColorReject` hacks. |
| **Everything in a plugin (RDG/no Source)** | SceneViewExtension runtime (public/Internal only) + public-RHI DXR baker. Drop `Renderer/Private` include paths from `MovableBakedGI.Build.cs`. Builds against a binary engine. |

---

## 6. Phased implementation (each phase = its own commit, buildable in VS)

- **Phase 0 — Clean-slate restructure** (no intended behavior change).
  New `MBGI*` module/file layout; delete dead backends (GpuSceneCapture, SceneCapture
  remnants) and the always-fail DXR stub; introduce `IMBGIBakeBackend` and wrap the existing
  CPU trace as `MBGICpuBakeBackend`; unify versioning; archive `Docs/*Fix*.md`. **Build in VS.**
- **Phase 1 — Self-contained runtime.** Replace the GI-plugin delegate with
  `FMBGISceneViewExtension`; remove `Renderer/Private` include paths; verify GI still renders
  and that it links **without private headers**. **Build in VS + visual check.**
- **Phase 2 — Movable box + skeletal.** Box-extent authoring, grid-from-spacing,
  rotation-correct sampling, staleness hint; make skeletal exclusion explicit.
- **Phase 3 — DXR baker.** Scene collector (static only), BLAS/TLAS, RG/CH/MS shaders,
  irradiance+distance accumulation, firefly clamp + angular filter (shared post-process).
- **Phase 4 — Adaptive + separable sky.** Bake relocation offsets + classification;
  per-probe skyVis + runtime separable-sky composite; retire the reject hacks. (Optional:
  ADGI ray-budget heuristics, R9G9B8 compression.)
- **Phase 5 — VR pass.** Drop view-bias / enforce stereo consistency; temporal-stability &
  perf check (target ≤~0.3 ms combined at 90/120 Hz); finalize `CLAUDE.md`.

**Verification each phase:** compile `Baker.sln` in Visual Studio; for runtime-visible phases,
launch the editor, set GI method = None, place an `AMBGIVolumeActor`, bake, and confirm the
result in-viewport (and in a stereo/VR preview for Phase 5).

---

## 7. Risks & mitigations

- **`FPostProcessingInputs` is an Internal header.** Ships with binary engines and is
  reachable via a `Renderer` dependency, but if a future engine hides it we fall back to the
  fully-public `PostRenderBasePassDeferred_RenderThread`. Both are prototyped in Phase 1.
- **GBuffer lifetime at PrePostProcess.** GBuffer must still be resident; verified it is
  exposed via `SceneTextures` at that hook. If a project strips GBuffer (forward/mobile), the
  pass early-outs (VR deferred is the target).
- **DXR baker complexity.** Baker-owned acceleration structures + SBT are non-trivial; the
  CPU reference backend stays as a correctness oracle and fallback. Build incrementally
  (geometry → BLAS/TLAS → single-bounce RG → accumulation → multi-bounce).
- **Movable-but-stale lighting.** Rigid moves are free; moving over *different* static
  geometry yields old lighting — surfaced as an editor hint, not silently wrong.
- **Every restructure step is git-committed**, so any regression is revertible.
