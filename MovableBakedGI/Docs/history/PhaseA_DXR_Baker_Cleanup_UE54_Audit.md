# Phase A DXR Baker Cleanup — UE 5.4 API Audit

This pass deliberately removes the experimental DXR baker implementation from the active build path.

## Rejected code paths

- SceneCapture bake: rejected because final color capture is not a GI source when the scene has no GI.
- PathTracer SceneCapture bake: rejected because it caused video-memory blowups and is still a capture path, not a dedicated probe-ray baker.
- Standalone RDG + renderer TLAS: rejected because renderer-owned RDG resources cannot be used in a separate local graph.
- ViewExtension/TLAS code copied from newer branches/examples: rejected until every symbol is checked against the local UE 5.4 Engine/Source API.

## Current active bake behavior

- CPU Reference Scene Trace remains available.
- Editor DXR Ray Tracing fails explicitly with an error message.
- Deprecated GPU Scene Capture enum value is hidden and blocked if an old asset selects it.

## Next implementation requirement

The next DXR implementation must be based on UE 5.4-verified API only. It must define the exact access path for:

1. ray tracing scene / TLAS
2. dispatch hook lifetime
3. shader parameter binding
4. GPU output buffers
5. GPU readback
6. DataAsset writeback

No code may be ported from 5.7/5.8 examples without comparing every symbol/signature against UE 5.4.
