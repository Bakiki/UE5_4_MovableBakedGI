# Runtime Sky Color Reject

NeutralAmbientReject removes only grey/white ambient (`min(rgb)`). A UE Skylight often adds a chromatic sky tint, especially blue, so the sky contribution can remain even when neutral ambient rejection is high.

This patch adds a separate sky-tint rejection stage after neutral extraction and before color bleed boost.

## Volume settings

Shown on `MovableBakedGIVolumeComponent` under `Static DDGI | Runtime Shader` when `Override Runtime Shader Settings` is enabled:

- `RuntimeSkyColorReject` (`0..1`)
- `RuntimeSkyRejectColor`

## CVars fallback

Used when component override is disabled:

```text
r.MovableBakedGI.SkyColorReject 0..1
r.MovableBakedGI.SkyRejectColorR 0.45
r.MovableBakedGI.SkyRejectColorG 0.55
r.MovableBakedGI.SkyRejectColorB 1.0
```

## Debug

```text
r.MovableBakedGI.Debug 14
```

shows the sky-tint portion removed from MBGI.
