#include "MBGIDDGIBakeSettings.h"

#include "Misc/Crc.h"

int64 UMBGIDDGIBakeSettings::ComputeSettingsHash() const
{
    uint32 Hash = 2166136261u;
    auto HashValue = [&Hash](const void* Data, int32 Size)
    {
        Hash = FCrc::MemCrc32(Data, Size, Hash);
    };

    const uint8 BakeBackendByte = static_cast<uint8>(BakeBackend);
    HashValue(&BakeBackendByte, sizeof(BakeBackendByte));
    HashValue(&RaysPerProbe, sizeof(RaysPerProbe));
    HashValue(&BounceCount, sizeof(BounceCount));
    HashValue(&bParallelCpuBake, sizeof(bParallelCpuBake));
    HashValue(&ParallelProbeThreshold, sizeof(ParallelProbeThreshold));
    HashValue(&DxrRaysPerProbe, sizeof(DxrRaysPerProbe));
    HashValue(&DxrBounceCount, sizeof(DxrBounceCount));
    HashValue(&bExcludeSkeletalMeshesFromDxrBake, sizeof(bExcludeSkeletalMeshesFromDxrBake));
    HashValue(&ProbeCaptureCubeResolution, sizeof(ProbeCaptureCubeResolution));
    HashValue(&bProbeCaptureUsePathTracing, sizeof(bProbeCaptureUsePathTracing));
    HashValue(&ProbeCaptureSamplesPerProbe, sizeof(ProbeCaptureSamplesPerProbe));
    HashValue(&bProbeCaptureDisablePostProcessing, sizeof(bProbeCaptureDisablePostProcessing));
    HashValue(&bProbeCaptureExcludeSkeletalMeshes, sizeof(bProbeCaptureExcludeSkeletalMeshes));
    HashValue(&bProbeCaptureCorrectViewDepthToRayDistance, sizeof(bProbeCaptureCorrectViewDepthToRayDistance));
    HashValue(&ProbeCaptureMissDepthThresholdCm, sizeof(ProbeCaptureMissDepthThresholdCm));
    HashValue(&ProbeCaptureRadianceScale, sizeof(ProbeCaptureRadianceScale));
    HashValue(&ProbeCaptureProbesPerEditorTick, sizeof(ProbeCaptureProbesPerEditorTick));
    HashValue(&IrradianceAngularFilterPasses, sizeof(IrradianceAngularFilterPasses));
    HashValue(&IrradianceAngularFilterStrength, sizeof(IrradianceAngularFilterStrength));
    HashValue(&IrradianceClamp, sizeof(IrradianceClamp));
    HashValue(&FireflyLuminanceClamp, sizeof(FireflyLuminanceClamp));
    HashValue(&bValidateBakeOutput, sizeof(bValidateBakeOutput));
    HashValue(&RandomSeed, sizeof(RandomSeed));
    HashValue(&MaxTraceDistanceCm, sizeof(MaxTraceDistanceCm));
    HashValue(&EnvironmentIntensity, sizeof(EnvironmentIntensity));
    HashValue(&DirectLightIntensityScale, sizeof(DirectLightIntensityScale));
    HashValue(&bUseDirectionalLights, sizeof(bUseDirectionalLights));
    HashValue(&bTraceDirectionalLightShadows, sizeof(bTraceDirectionalLightShadows));

    const FVector4f Sky(SkyColor.R, SkyColor.G, SkyColor.B, SkyColor.A);
    const FVector4f Ground(GroundColor.R, GroundColor.G, GroundColor.B, GroundColor.A);
    const FVector4f Albedo(FallbackAlbedo.R, FallbackAlbedo.G, FallbackAlbedo.B, FallbackAlbedo.A);
    HashValue(&Sky, sizeof(Sky));
    HashValue(&Ground, sizeof(Ground));
    HashValue(&Albedo, sizeof(Albedo));

    return static_cast<int64>(Hash);
}
