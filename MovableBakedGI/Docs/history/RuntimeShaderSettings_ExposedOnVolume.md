# Runtime Shader Settings Exposed on Volume

Adds per-volume runtime shader controls to `UMovableBakedGIVolumeComponent`, visible on `AMovableBakedGIVolumeActor` through its root GI volume component.

## Added Properties

Category: `Static DDGI|Runtime Shader`

- `bOverrideRuntimeShaderSettings`
- `RuntimeNeutralAmbientReject`
- `RuntimeColorBleedBoost`
- `RuntimeMinIndirect`
- `RuntimeSkyColorReject`
- `RuntimeSkyRejectColor`

When the override is enabled, the component values are sent to the render thread with the volume state and used by the fullscreen GI shader. When disabled, the existing global CVars remain the fallback:

- `r.MovableBakedGI.NeutralAmbientReject`
- `r.MovableBakedGI.ColorBleedBoost`
- `r.MovableBakedGI.MinIndirect`
- `r.MovableBakedGI.SkyColorReject`
- `r.MovableBakedGI.SkyRejectColorR/G/B`

The existing per-volume `Intensity` property remains the main GI strength control.
