# Viewport Probe Debug UE 5.4 Material Domain Compile Fix

UE 5.4 does not expose `MD_Surface` as an unqualified identifier in this plugin translation unit.

The solid probe-sphere debug material fallback now uses the qualified enum value:

```cpp
UMaterial::GetDefaultMaterial(EMaterialDomain::MD_Surface)
```

This keeps the vertex-color material path unchanged and only fixes the fallback compile path.
