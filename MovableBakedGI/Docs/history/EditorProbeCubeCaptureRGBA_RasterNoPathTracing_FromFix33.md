# Editor Raster Probe Cube Capture RGBA from fix33

This backend is direct-from-fix33 plus the SceneCaptureCube RGBA ray-data source, with PathTracing hard-disabled.

Reason: UE 5.4 D3D12 logs show repeated Explicit View Heap allocations and CreateDescriptorHeap E_OUTOFMEMORY when PathTracing is enabled on SceneCaptureCube. RenderTargetCube memory remains small, so the failure is descriptor heap pressure, not cubemap resolution.

Runtime remains unchanged. The bake uses one reused SceneCaptureCube component, one cube render target, no persistent ViewState, and one CaptureScene per probe. RGB is HDR scene color and A is scene depth.
