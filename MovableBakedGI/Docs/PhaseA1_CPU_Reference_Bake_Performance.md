# Phase A.1 CPU Reference Bake Performance

This patch optimizes the active CPU Reference Scene Trace backend without changing the runtime architecture.

## What changed

- Probe work is precomputed once before the bake:
  - probe world position
  - irradiance tile origin
  - distance tile origin
- Octahedral direction tables are precomputed once per atlas size.
- CPU reference bake can run one probe per worker task using `ParallelFor`.
- Each probe/texel uses a deterministic local `FRandomStream` derived from `RandomSeed`, probe index and texel coordinate.
- Scene lights are still collected once before the bake.
- Skeletal mesh components are still ignored once through the shared base `FCollisionQueryParams`.
- Asset data is still written once at the end through the existing DataAsset path.
- No SceneCapture, PathTracer capture, runtime DXR, polling, or fallback bake was added.

## New bake settings

In `MBGIDDGIBakeSettings`:

```cpp
bool bParallelCpuBake = true;
int32 ParallelProbeThreshold = 32;
```

Disable `bParallelCpuBake` only for debugging custom engine/collision-threading issues. Small volumes below `ParallelProbeThreshold` run serially to avoid task overhead.

## Determinism

The previous CPU bake used a single shared random stream. The parallel bake now uses per-texel deterministic seeds so the result does not depend on task execution order.

## Performance expectation

This does not make the CPU reference backend as fast as a real validated DXR backend. It removes avoidable CPU overhead and uses available worker cores for the currently active, correct reference path.

Recommended test settings:

```text
ProbeCounts = 8,4,8
IrradianceOctSize = 8
DistanceOctSize = 16
RaysPerProbe = 128-256
BounceCount = 1
bParallelCpuBake = true
```

For higher quality after validating the result:

```text
ProbeCounts = 16,8,16
RaysPerProbe = 512
BounceCount = 1
```

Do not use BounceCount=2 as a default until the validated DXR backend exists or until CPU bake time is acceptable for your content.
