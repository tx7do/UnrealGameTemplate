param(
    [string]$EngineRoot = $(if ($env:UE_ROOT) { $env:UE_ROOT } else { "C:\Program Files\Epic Games\UE_5.9" }),
    [ValidateSet("all", "build", "test", "smoke")]
    [string]$Mode = "all"
)

$ErrorActionPreference = "Stop"
$ToolsDir = $PSScriptRoot

if ($Mode -eq "all" -or $Mode -eq "build") {
    Write-Host "=== [CI] Step 1: Build Editor ==="
    & powershell -ExecutionPolicy Bypass -File (Join-Path $ToolsDir "build.ps1") -EngineRoot $EngineRoot
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
}

if ($Mode -eq "all" -or $Mode -eq "test") {
    Write-Host "`n=== [CI] Step 2: Run UE Automation Tests ==="
    & powershell -ExecutionPolicy Bypass -File (Join-Path $ToolsDir "test.ps1") -EngineRoot $EngineRoot
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
}

if ($Mode -eq "all" -or $Mode -eq "smoke") {
    Write-Host "`n=== [CI] Step 3: Run Headless Smoke Test ==="
    & python (Join-Path $ToolsDir "player_smoke.py") --engine $EngineRoot
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
}

Write-Host "`n=== [CI] ALL CHECKS PASSED ==="
exit 0
