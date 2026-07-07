# MovableBakedGI Static DDGI Rewrite

This rewrite replaces the patch/prototype pipeline with a DataAsset-based Static DDGI architecture for UE 5.4.

## Runtime contract

- Runtime does not use DXR, hardware ray tracing, compute bake, polling, delayed refresh loops, generated VolumeTexture assets, or per-frame texture/resource creation.
- `UMBGIStaticDDGIAsset` is the only visible content asset for baked GI data.
- `UMovableBakedGIVolumeComponent` exposes only the runtime controls: DDGI Asset, State A, State B, Blend Alpha, Intensity, Normal Bias, View Bias, Priority.
- CPU asset arrays are uploaded once into transient RHI Texture2D atlases when the component registers, asset/state changes, or a bake completes.
- Transform, blend, intensity, and bias changes update renderer parameters only.

## Data model

Each `FMBGIDDGIState` stores:

- `IrradianceData`: flattened RGBA16F octahedral irradiance atlas.
- `DistanceData`: flattened RGBA16F octahedral distance/visibility atlas.
- Bake metadata: GUID, time, baked transform, state hash, sample settings.

No `UVolumeTexture` or loose SH texture asset is created.

## Renderer path

The plugin registers Unreal's Dynamic Global Illumination Plugin delegate. The shader reconstructs world position from depth, reads world normals from GBufferA, samples eight nearest probes, applies distance/visibility weighting, and blends A/B only when `0 < BlendAlpha < 1`.

## Editor path

The editor baker writes directly into the assigned DataAsset state. It is deterministic for the same settings and scene collision. The details panel exposes Bake State A, Bake State B, Bake New State, Apply Asset, and Validate Asset.
