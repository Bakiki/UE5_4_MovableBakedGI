# Runtime Neutral Ambient Reject / Color Bleed Control

Adds runtime shader controls to reduce Skylight-like neutral ambient from the MBGI contribution before it is additively composed into SceneColor.

Problem:

- UE Skylight already brightens the scene.
- The baked probe irradiance can also contain neutral sky/ambient energy.
- Adding both makes dark areas too bright and flat.

Controls:

```text
r.MovableBakedGI.NeutralAmbientReject 0..1
r.MovableBakedGI.ColorBleedBoost 0..8
r.MovableBakedGI.MinIndirect 0..10
```

Default:

```text
r.MovableBakedGI.NeutralAmbientReject 0.65
r.MovableBakedGI.ColorBleedBoost 1.25
r.MovableBakedGI.MinIndirect 0
```

Debug views:

```text
r.MovableBakedGI.Debug 1   adjusted GI only
r.MovableBakedGI.Debug 5   raw probe irradiance
r.MovableBakedGI.Debug 12  rejected neutral ambient
r.MovableBakedGI.Debug 13  color excess / color bleed
```

Use `Debug 5` vs `Debug 1` to check how much neutral ambient is removed.
