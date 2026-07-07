# Editor Probe Cube Capture RGBA Tick-Sliced Backend

Direct-from-fix33 patch.

The SceneCaptureCube backend no longer captures all probes inside one blocking BakeState() call. It starts an editor ticker session and processes a small number of probes per editor tick. Default is one probe per editor tick.

Runtime path is unchanged. This is editor-only bake code.

Key constraints:

- one shared TextureRenderTargetCube for the whole bake
- one shared SceneCaptureCube component for the whole bake
- one capture/readback/integration per probe
- no PathTracing on SceneCaptureCube
- no persistent SceneCapture ViewState
- default ProbeCaptureProbesPerEditorTick = 1

This is specifically to avoid D3D12 explicit descriptor heap spikes caused by doing thousands of SceneCaptureCube renders inside a single editor/render frame.
