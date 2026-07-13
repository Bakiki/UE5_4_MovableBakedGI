# Phase A.4 - RTXGI-style CPU Reference Probe Update

This patch changes the CPU reference bake from direct ray-to-atlas writes to a two-stage probe update.

## Removed behavior

The previous CPU path traced a Hammersley ray sequence per probe and immediately evaluated each octahedral irradiance texel from those raw directions. Even with low-discrepancy sampling, individual ray spokes could remain visible as star-shaped patterns in Debug 5 and in the final GI composite.

## New behavior

For every probe:

1. Trace a deterministic full-sphere Hammersley ray sequence.
2. Store intermediate ray data:
   - world direction
   - radiance
   - normalized hit distance
   - normalized distance squared
   - hit ratio
3. Reconstruct the irradiance octa tile from the ray-data buffer using a normalized angular cosine kernel.
4. Reconstruct the distance octa tile from the same ray-data buffer using directional moment filtering.
5. Copy octa tile borders.
6. Run the existing bake-time angular prefilter.

This mirrors the important DDGI separation used by RTXGI-style pipelines: ray tracing produces ray data; a separate update step produces probe irradiance and distance textures. Raw ray results are no longer written directly as visible atlas texels.

## Still intentionally not included

- No SceneCapture bake.
- No Path Tracer capture.
- No renderer-private DXR/TLAS path.
- No runtime ray tracing.
- No screen-space blur.
- No polling or refresh hacks.

## Testing

After installing this patch, old bakes are invalid for comparison.

Recommended first test:

```text
BakeBackend = CPU Reference Scene Trace
RaysPerProbe = 512
BounceCount = 1
IrradianceAngularFilterPasses = 1 or 2
IrradianceAngularFilterStrength = 0.35 - 0.65
```

Then inspect:

```text
r.MovableBakedGI.Debug 5
```

The raw irradiance debug should no longer show hard Hammersley/star spokes. Remaining artifacts are more likely to come from low probe density, fallback material approximation, or runtime distance/visibility weighting.
