param(
    [string]$EngineRoot = $(if ($env:UE_ROOT) { $env:UE_ROOT } else { "C:\Program Files\Epic Games\UE_5.9" }),
    [string]$Filter = "GameTemplate"
)

$ErrorActionPreference = "Stop"
$ProjectRoot = Split-Path -Parent $PSScriptRoot
$UProject = Join-Path $ProjectRoot "UnrealGameTemplate.uproject"
$EditorCmd = Join-Path $EngineRoot "Engine\Binaries\Win64\UnrealEditor-Cmd.exe"
$ReportDir = Join-Path $ProjectRoot "Saved\AutomationReports"

if (-not (Test-Path $EditorCmd)) {
    throw "UnrealEditor-Cmd.exe not found at: $EditorCmd"
}

New-Item -ItemType Directory -Force -Path $ReportDir | Out-Null

Write-Host "Running UE Automation Tests matching '$Filter' ..."
& $EditorCmd "$UProject" `
    -ExecCmds="Automation RunTests $Filter;Quit" `
    -ReportExportPath="$ReportDir" `
    -TestExit="Automation Test Queue Empty" `
    -NullRHI -NoSound -Unattended -NoSplash -stdout -FullStdOutLogOutput
exit $LASTEXITCODE
