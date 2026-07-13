# Runtime Profiling UE 5.4 Compile Fix

This patch removes the invalid include `ProfilingDebugging/GPUProfiler.h` from the plugin runtime renderer.

UE 5.4 still shows the GI pass in ProfileGPU through the existing RDG event:

```text
MovableBakedGI.Apply
```

CPU counters remain available via:

```text
stat MovableBakedGI
```

Cvars remain:

```text
r.MovableBakedGI.Enable 0/1
r.MovableBakedGI.ProfileLog 0/1
```
