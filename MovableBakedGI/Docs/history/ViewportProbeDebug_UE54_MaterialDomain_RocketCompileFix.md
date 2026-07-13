# Viewport Probe Debug - UE 5.4 MaterialDomain/Rocket Compile Fix

Fixes the solid probe sphere debug renderer for UE 5.4 plugin/Rocket builds.

Changes:
- Removes the dependency on `UMaterial::GetDefaultMaterial(MD_Surface)` from `MovableBakedGIVolumeComponent.cpp`.
- Uses `GEngine->VertexColorMaterial` as the plugin-safe solid debug mesh material.
- Falls back to wire debug only if the engine vertex-color material is unavailable.
- Removes the two local sphere-color sampling lambdas from the solid sphere builder call sites.

Reason:
- `EMaterialDomain` is an unscoped enum in the UE material API; `EMaterialDomain::MD_Surface` is invalid.
- `MD_Surface` has also produced plugin/Rocket compile issues depending on include/module context.
- The probe debug renderer only needs a vertex-color material, so the default surface material lookup is unnecessary.
