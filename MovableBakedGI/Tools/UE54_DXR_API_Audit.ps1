param(
    [string]$UE = "E:\UE5\UE_5.4\Engine\Source"
)

if (!(Test-Path $UE)) {
    Write-Error "UE source path not found: $UE"
    exit 1
}

$Queries = @(
    @{ Name = "FRHIRayTracingScene"; Pattern = "class FRHIRayTracingScene"; Path = "$UE\Runtime\RHI\Public" },
    @{ Name = "FRHIRayTracingGeometry"; Pattern = "class FRHIRayTracingGeometry"; Path = "$UE\Runtime\RHI\Public" },
    @{ Name = "FRayTracingGeometryInitializer"; Pattern = "struct FRayTracingGeometryInitializer"; Path = "$UE\Runtime\RHI\Public" },
    @{ Name = "FRayTracingSceneInitializer"; Pattern = "struct FRayTracingSceneInitializer"; Path = "$UE\Runtime\RHI\Public" },
    @{ Name = "FRayTracingSceneBuildParams"; Pattern = "struct FRayTracingSceneBuildParams"; Path = "$UE\Runtime\RHI\Public" },
    @{ Name = "FRayTracingGeometryInstance"; Pattern = "FRayTracingGeometryInstance"; Path = "$UE" },
    @{ Name = "RHICreateRayTracingGeometry"; Pattern = "RHICreateRayTracingGeometry"; Path = "$UE\Runtime" },
    @{ Name = "RHICreateRayTracingScene"; Pattern = "RHICreateRayTracingScene"; Path = "$UE\Runtime" },
    @{ Name = "BuildAccelerationStructure"; Pattern = "BuildAccelerationStructure"; Path = "$UE\Runtime\RHI\Public" },
    @{ Name = "AddEnqueueCopyPass"; Pattern = "AddEnqueueCopyPass"; Path = "$UE\Runtime\RenderCore\Public" },
    @{ Name = "RayQuery template syntax"; Pattern = "RayQuery<"; Path = "$UE" }
)

foreach ($Q in $Queries) {
    Write-Host "`n=== $($Q.Name) ==="
    rg --line-number --context 2 $Q.Pattern $Q.Path
    if ($LASTEXITCODE -ne 0) {
        Write-Warning "Missing or not found: $($Q.Name)"
    }
}
