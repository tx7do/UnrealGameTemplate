param(
    [string]$EngineRoot = $(if ($env:UE_ROOT) { $env:UE_ROOT } else { "C:\Program Files\Epic Games\UE_5.9" }),
    [string]$Platform = "Win64",
    [string]$Configuration = "Development",
    [string]$ArchiveDir = ""
)

$ErrorActionPreference = "Stop"
$ProjectRoot = Split-Path -Parent $PSScriptRoot
$UProject = Join-Path $ProjectRoot "UnrealGameTemplate.uproject"
$RunUAT = Join-Path $EngineRoot "Engine\Build\BatchFiles\RunUAT.bat"
if ([string]::IsNullOrWhiteSpace($ArchiveDir)) {
    $ArchiveDir = Join-Path $ProjectRoot "Build"
}

if (-not (Test-Path $RunUAT)) {
    throw "RunUAT.bat not found at: $RunUAT"
}

Write-Host "Packaging $Platform $Configuration -> $ArchiveDir ..."
& $RunUAT BuildCookRun `
    -project="$UProject" `
    -noP4 `
    -platform=$Platform `
    -clientconfig=$Configuration `
    -build -cook -stage -pak -archive `
    -archivedirectory="$ArchiveDir" `
    -utf8output
exit $LASTEXITCODE
