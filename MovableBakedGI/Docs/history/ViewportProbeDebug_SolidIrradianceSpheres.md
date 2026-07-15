# Viewport Probe Debug: Solid Irradiance Spheres

This debug mode visualizes baked probes as solid low-poly viewport spheres.

Commands:

```text
r.MovableBakedGI.DebugProbes 1
r.MovableBakedGI.DebugProbeSize 20
r.MovableBakedGI.DebugProbeSegments 16
r.MovableBakedGI.DebugProbeMaxCount 0
```

Modes:

```text
0 = off
1 = solid irradiance-gradient spheres
2 = solid hit-ratio spheres
3 = solid mean-distance spheres
```

Mode 1 samples the baked irradiance octa tile in the six main probe directions and uses a vertex-colored solid sphere so the viewport shows the directional irradiance gradient around each probe.
