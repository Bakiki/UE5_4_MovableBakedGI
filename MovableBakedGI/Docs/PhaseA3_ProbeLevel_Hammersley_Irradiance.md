# Phase A.3 - Probe-Level Hammersley Irradiance Integration

This patch removes the remaining star-shaped CPU-bake artefact source in the reference baker.

Previous CPU reference baker behavior:

- each octahedral irradiance texel traced a tiny independent cosine-hemisphere sequence
- the total ray count was roughly `RaysPerProbe`, but the rays were split into small directional clusters
- low sample counts made those clusters visible as star/fan shaped directional artefacts in the stored probe irradiance

New behavior:

- each probe traces one deterministic full-sphere Hammersley sequence
- every traced radiance sample is splatted into every irradiance octa texel using the correct cosine kernel
- the estimator uses `4 * PI / RayCount` for uniform-sphere integration
- firefly clamping and atlas validation remain bake-time only
- runtime sampling/composite is unchanged

Important: this is not a screen blur, not a runtime hack, and not a hidden fallback. It changes the data written into the `UMBGIStaticDDGIAsset` so the irradiance atlas stores integrated probe irradiance instead of directional ray clusters.

Old bakes should be regenerated.

Recommended test values:

- `BakeBackend = CPU Reference Scene Trace`
- `ProbeCounts = 8,4,8` for iteration
- `RaysPerProbe = 256` minimum
- `RaysPerProbe = 512` recommended
- `BounceCount = 1`
- `IrradianceAngularFilterPasses = 1 or 2`
- `IrradianceAngularFilterStrength = 0.35 - 0.65`

If star artefacts remain after this patch, the next likely source is the distance/visibility atlas. That should be fixed by distance-moment multisampling, not by screen-space blur.
