# Phase A.2 — Bake Quality + Validation

This patch improves the working CPU reference bake without adding SceneCapture, PathTracer capture, Renderer-private TLAS access, runtime DXR, or any hidden fallback path.

## Changes

- CPU primary irradiance samples now use a deterministic Hammersley / low-discrepancy sequence per probe texel instead of per-texel random directions only.
- Per-ray firefly rejection is applied before irradiance integration through `FireflyLuminanceClamp`.
- The existing probe-space angular filter remains a bake-time data stabilization step, not a screen-space blur.
- Every bake validates the generated irradiance and distance atlases for NaN, Inf, negative invalid moments, and empty output.
- If validation fails and `bValidateBakeOutput` is true, the previous state data is restored and the failed bake is rejected.
- Successful bakes print concise statistics to the Output Log when `bLogBakeStats` is true.
- Optional JSON stats export can be enabled with `bWriteBakeStatsJson`; files are written to `Saved/MovableBakedGI/`.

## New Bake Settings

- `FireflyLuminanceClamp`: per-ray luminance clamp before integration. Default: `16.0`.
- `bValidateBakeOutput`: reject invalid output. Default: `true`.
- `bLogBakeStats`: write a stats line after successful bake. Default: `true`.
- `bWriteBakeStatsJson`: write JSON stats to disk. Default: `false`.

## Stats Logged

- bake backend
- probe count
- bake seconds
- scene light count
- ignored skeletal mesh count
- total irradiance samples
- firefly clamp count
- distance ray count
- distance hit count
- average / min / max irradiance luminance
- average hit ratio
- invalid value count

## Notes

This is still the CPU reference baker. It is intended to make the current bake output measurable and stable before the UE 5.4 DXR backend is reintroduced against validated API. It does not add any runtime ray tracing or runtime compute bake.
