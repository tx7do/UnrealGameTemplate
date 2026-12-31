param(
    [string]$EngineRoot = $(if ($env:UE_ROOT) { $env:UE_ROOT } else { "C:\Program Files\Epic Games\UE_5.9" }),
    [string]$Target = "UnrealGameTemplateEditor",
    [string]$Platform = "Win64",
    [string]$Configuration = "Development"
)

$ErrorActionPreference = "Stop"
$ProjectRoot = Split-Path -Parent $PSScriptRoot
$UProject = Join-Path $ProjectRoot "UnrealGameTemplate.uproject"
$BuildBat = Join-Path $EngineRoot "Engine\Build\BatchFiles\Build.bat"

if (-not (Test-Path $BuildBat)) {
    throw "Unreal Build.bat not found at: $BuildBat"
}

Write-Host "Building $Target $Platform $Configuration ..."
& $BuildBat $Target $Platform $Configuration -Project="$UProject" -WaitMutex -FromMsBuild
exit $LASTEXITCODE
