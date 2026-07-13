# Runtime Profiling - Static DDGI

Built on the working tick-sliced SceneCapture bake baseline.

## Runtime GPU timing

Use `ProfileGPU` or `stat gpu` in VR Preview / Standalone with the same HMD resolution and screen percentage used for performance testing.

The runtime GI fullscreen pass is now marked as:

```text
MovableBakedGI.Apply
```

Measure cost by toggling the renderer:

```text
r.MovableBakedGI.Enable 0
ProfileGPU

r.MovableBakedGI.Enable 1
ProfileGPU
```

The difference is the runtime cost of the plugin GI path. The `MovableBakedGI.Apply` marker is the direct per-frame GPU pass cost.

## CPU stats

Use:

```text
stat MovableBakedGI
```

Important counters:

```text
Render Diffuse Indirect Delegate
Apply Pass Setup
Upload Atlas
Uploaded Volume States
Rendered Views
Skipped Views
```

## Optional logs

```text
r.MovableBakedGI.ProfileLog 1
```

This prints lightweight breadcrumbs when states upload or views are skipped. It does not replace `ProfileGPU` for GPU milliseconds.
