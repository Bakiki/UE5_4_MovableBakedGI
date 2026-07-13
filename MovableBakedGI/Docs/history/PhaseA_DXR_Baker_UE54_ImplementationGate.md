# Phase A DXR Baker Gate - UE 5.4

This document is part of the Static DDGI rewrite. It exists to prevent another chain of version-mismatched DXR patches.

## Current Phase A state

The plugin keeps the production runtime clean:

- Runtime does not use DXR.
- Runtime does not create or update probes.
- Runtime only uploads `UMBGIStaticDDGIAsset` CPU bytes to transient GPU atlases and samples them in the GI shader.

The Editor DXR backend is visible as the production target, but it is not allowed to run until the UE 5.4 DXR adapter has passed the local source audit below. The backend must fail loudly instead of silently using CPU traces, SceneCapture, Path Tracer capture, or renderer-private symbols copied from UE 5.7/5.8 examples.

## APIs allowed for the next DXR adapter

Allowed API areas:

- `RHIResources.h`
- `RHICommandList.h`
- `DynamicRHI.h`
- `RenderGraphBuilder.h`
- `RenderGraphUtils.h`
- `RayTracingGeometryInstance.h`, only if it is present in the installed UE 5.4 source tree

Allowed concepts:

- Baker-owned BLAS/TLAS
- Global Shader / RDG compute dispatch
- Inline RayQuery only when SM6 + DXR 1.1 are available
- One GPU readback per output buffer at the end of the bake

Blocked concepts:

- SceneCapture GI bake
- PathTracer capture bake
- FinalColor capture bake
- Renderer `FViewInfo` private member access
- Renderer `FRayTracingScene::GetLayerView()` resource reuse in a standalone RDG graph
- `FSceneViewExtensionBase` used as a way to steal renderer TLAS/SBT state
- Any fallback that writes fake DXR data into the DataAsset

## Local UE 5.4 source audit

Run this against the installed engine source before writing the next DXR implementation:

```powershell
$UE="E:\UE5\UE_5.4\Engine\Source"

rg "class FRHIRayTracingScene" "$UE\Runtime\RHI\Public"
rg "class FRHIRayTracingGeometry" "$UE\Runtime\RHI\Public"
rg "struct FRayTracingGeometryInitializer" "$UE\Runtime\RHI\Public"
rg "struct FRayTracingSceneInitializer" "$UE\Runtime\RHI\Public"
rg "struct FRayTracingSceneBuildParams" "$UE\Runtime\RHI\Public"
rg "FRayTracingGeometryInstance" "$UE"
rg "RHICreateRayTracingGeometry" "$UE\Runtime"
rg "RHICreateRayTracingScene" "$UE\Runtime"
rg "BuildAccelerationStructure" "$UE\Runtime\RHI\Public"
rg "AddEnqueueCopyPass" "$UE\Runtime\RenderCore\Public"
rg "RayQuery<" "$UE"
```

The adapter must be written only after the exact UE 5.4 signatures are known.

## Acceptance criteria before enabling Editor DXR Ray Tracing

- C++ compiles in UE 5.4 Development Editor without Renderer-private 5.7/5.8 symbols.
- No global shader compiler error at editor startup.
- Bake button cannot crash when DXR is unavailable.
- DXR backend does not modify the DataAsset on failure.
- DXR backend produces exact expected byte counts for irradiance and distance data before writing to a state.
- Skeletal mesh components are excluded.
- Movable static mesh components are included.
- No SceneCapture or PathTracer capture code exists in the active backend.
