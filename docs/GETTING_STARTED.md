# Getting Started

This guide walks you through setting up, building, testing, running, packaging, and extending **UnrealGameTemplate** on Unreal Engine 5.9.

---

## 1. Prerequisites

| Requirement | Notes |
|---|---|
| **Unreal Engine 5.9** | Default path assumed by scripts: `D:\Programs\Epic Games\UE_5.9`. Override with `-EngineRoot` (PowerShell) or `--engine` (Python). |
| **Visual Studio 2022 / 2026** | Install the *Game development with C++* workload (MSVC + Windows 10/11 SDK). |
| **Python 3.9+** | Optional, used only by `tools/new_game.py`, `tools/deploy.py`, `tools/serve_hotupdate.py`, and `tools/player_smoke.py`. |

---

## 2. Build & Verify (One Command)

Run the full CI pipeline from the repository root:

```powershell
.\tools\ci.ps1
```

You can also run each stage individually:

```powershell
# Build Editor target (UnrealGameTemplate + UnrealGameTemplateEditor + Uba plugin)
.\tools\build.ps1

# Run all 13 UE Automation Tests (report exported to Saved/AutomationReports/)
.\tools\test.ps1

# Run headless startup smoke check (-game -smoke-test -NullRHI)
python .\tools\player_smoke.py
```

If Unreal Engine is installed in a different folder:

```powershell
.\tools\ci.ps1 -EngineRoot "C:\Epic Games\UE_5.9"
```

---

## 3. Run the Template

### Option A: Standalone Window (Fastest, No Cooking Required)

```powershell
& "D:\Programs\Epic Games\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe" `
  "D:\GameCode\UnrealGameTemplate\UnrealGameTemplate.uproject" -game
```

Optional launch flags:
- `-debug-hud` — opens the FPS / memory / active game overlay immediately on startup.
- `-smoke-test` — validates `games.json` after engine startup and exits with code `0` (pass) or `1` (fail).

### Option B: Open in Unreal Editor

Double-click `UnrealGameTemplate.uproject`. Once loaded, you will see a **`GameTemplate`** menu in the top menu bar with:
- **Run Diagnostics** — checks `games.json`, `GTUbaSettings`, `GTHotUpdateSettings`, and cache state.
- **Clear HotUpdate Cache** — deletes `Saved/HotUpdate/`.
- **Clear Default Save Dir** — deletes `Saved/SaveGames/`.
- **Open Saved Directory** — opens `Saved/` in Windows Explorer.

---

## 4. Create a New Game Entry

To switch from single-game mode to multi-game matrix mode (or scaffold a new game module):

```powershell
python .\tools\new_game.py racing "极速赛车" --name-en "Speed Racing"
```

This command:
1. Appends an entry to `Content/Games/games.json` with an auto-incremented `chunkId`.
2. Creates `Content/Games/racing/{Maps,Blueprints,Audio,UI}`.

Next time you launch the game, the top bar badge automatically switches from `[Single]` to `[Matrix]` and the new entry appears in the bottom-left Game Hall panel.

---

## 5. Package a Standalone Windows `.exe`

To produce a distributable, cooked `.exe` under `Build\Windows\`:

```powershell
.\tools\package.ps1
```

Then smoke-test the packaged executable:

```powershell
python .\tools\player_smoke.py --exe .\Build\Windows\UnrealGameTemplate.exe
```

To build only the Game binary without cooking:

```powershell
.\tools\build.ps1 -Target UnrealGameTemplate
```

> **Note**: Running an *uncooked* `Binaries\Win64\UnrealGameTemplate.exe` directly will crash during D3D12 shader initialization because cooked shader caches and content do not exist yet. Always use `UnrealEditor.exe ... -game` during development or `.\tools\package.ps1` for a standalone executable.

---

## 6. Troubleshooting

| Symptom | Cause | Fix |
|---|---|---|
| `Unable to build while Live Coding is active` | Game or Editor window is still open and locking the DLL | Close the running window and re-run `.\tools\build.ps1`, or press `Ctrl+Alt+F11` for Live Coding. |
| `Binaries\Win64\UnrealGameTemplate.exe` crashes on launch | Binary is uncooked (no cooked shaders/assets) | Run via `UnrealEditor.exe ... -game`, or package properly with `.\tools\package.ps1`. |
| Menu does not appear when replacing `UGTGameInstance` | Mounting Slate widgets inside `UGameInstance::Init()` runs before `GameViewport` exists | Mount viewport widgets in `UGameInstance::OnStart()` or `APlayerController::BeginPlay()`. |
| Debug HUD blocks clicks on buttons underneath | `SOverlay` defaults to `EVisibility::Visible` | Keep `SetVisibility(EVisibility::HitTestInvisible)` on read-only overlays. |
| `games.json` changes do not show up | A cached copy exists in `Saved/HotUpdate/games.json` | Run `GameTemplate -> Clear HotUpdate Cache` in the Editor or delete `Saved/HotUpdate/`. |
