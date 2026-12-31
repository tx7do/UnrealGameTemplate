# UnrealGameTemplate

**English** | [简体中文](README.zh-CN.md) | [日本語](README.ja.md)

A production-ready **Unreal Engine 5.9 C++** game engineering template designed around clean `UGameInstanceSubsystem` architecture, pure-C++ Slate UI (zero binary `.uasset` dependencies), multi-slot atomic saves, localization, remote manifest hot-updates with HMAC-SHA1 verification, `ChunkDownloader` integration, an Editor tools menu, automated CI/smoke scripts, and the **GoWind UBA Unreal SDK**.

> **Container Model**: One codebase supports both **single-game** and **multi-game matrix** deployments. Switch modes simply by changing the number of enabled entries in `Content/Games/games.json` — zero C++ changes required.

---

## Table of Contents

- [Quick Start](#quick-start)
- [What's Included](#whats-included)
- [Directory Structure](#directory-structure)
- [Single-Game vs Multi-Game Mode](#single-game-vs-multi-game-mode)
- [Launch Arguments & Controls](#launch-arguments--controls)
- [Documentation](#documentation)
- [Requirements](#requirements)
- [License](#license)

---

## Quick Start

### 1. Run the Full CI Pipeline (Build + Tests + Smoke Test)

```powershell
.\tools\ci.ps1
```

This runs:
1. `tools\build.ps1` — builds `UnrealGameTemplateEditor` (Win64 Development)
2. `tools\test.ps1` — runs all **13 UE Automation Tests** under `GameTemplate.*`
3. `tools\player_smoke.py` — launches headless `-game -smoke-test -NullRHI` and verifies exit code `0`

### 2. Launch the Template Immediately (No Cooking Required)

```powershell
& "D:\Programs\Epic Games\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe" `
  "D:\GameCode\UnrealGameTemplate\UnrealGameTemplate.uproject" -game
```

Out of the box you get:
- Top bar with mode badge (`[Single]` / `[Matrix]`), save slot switcher (`Slot 0/1/2`), language switcher (`zh-CN` / `en`), Debug HUD toggle (`F1`), and System Menu (`Esc`).
- Bottom-left Game Hall panel listing entries from `Content/Games/games.json`, plus a removable Sample Game card (`+1 Score`, `Reset`, `Restart`).
- System Menu with **Resume**, **Settings Panel** (Music, SFX, Vibration, FPS `30/60/120`, Language, Clear Active Slot), and a **two-step Confirm Return to Hall** dialog.

### 3. Add a New Game Entry

```powershell
python .\tools\new_game.py racing "极速赛车" --name-en "Speed Racing"
```

This appends the entry to `Content/Games/games.json` with the next `chunkId` and creates `Content/Games/racing/{Maps,Blueprints,Audio,UI}`.

### 4. Package a Standalone Windows `.exe`

```powershell
.\tools\package.ps1
python .\tools\player_smoke.py --exe .\Build\Windows\UnrealGameTemplate.exe
```

---

## What's Included

| Category | Capability | Key Files |
|---|---|---|
| **Bootstrap** | GameInstance container (`-smoke-test`, `-debug-hud`), `GameMode`, `PlayerController` (`Esc`/`F1`) | `Core/GTGameInstance.h`, `GTGameMode.h`, `GTPlayerController.h` |
| **Game Registry** | JSON manifest parser (`games.json`), single/matrix mode detection, duplicate-ID validation | `Content/Games/games.json`, `Core/GTGameRegistry.h` |
| **Flow & Loading** | Level transitions, restart, return-to-hall, automatic loading overlay | `Core/GTGameFlowSubsystem.h` |
| **Save System** | Multi-slot (`0..99`), atomic `.tmp`→`.bak` replace, backup recovery, versioned migration, optional AES-256 | `Core/GTSaveSubsystem.h`, `Common/GTAtomicFile.h`, `Common/GTCryptoUtils.h` |
| **Player Settings** | Music, SFX, Vibration, Target FPS (`30–240`), Language — shared across save slots | `Common/GTPlayerSettingsSubsystem.h` |
| **Localization** | Lightweight table + fallback (`current` → `zh-CN` → `key`), built-in `zh-CN` & `en` UI strings | `Common/GTLocalizationSubsystem.h` |
| **Core Utilities** | SemVer parsing/comparison, MD5/SHA-1/AES-256, byte/duration formatting | `Common/GTVersionUtils.h`, `GTCryptoUtils.h`, `GTFormatUtil.h` |
| **Gameplay Helpers** | Decoupled `FName` EventBus (snapshot-safe), Pause (auto-pause on background), LIFO GameScope cleanup, Actor ObjectPool, Audio (linked to settings) | `Core/GTEventBusSubsystem.h`, `GTGamePauseSubsystem.h`, `GTGameScopeSubsystem.h`, `GTObjectPoolSubsystem.h`, `GTAudioSubsystem.h` |
| **Hot-Update & Integrity** | `dev`/`test`/`prod` environments, HTTP `games.json` fetch, RFC 2104 HMAC-SHA1 signature check, `minAppVersion` gate, atomic cache & bundled fallback | `Core/GTUpdateManagerSubsystem.h`, `Common/GTRegistrySignature.h` |
| **Chunk Delivery** | `ChunkDownloader` plugin wrapper for per-game chunk download & mount | `Core/GTChunkUpdateSubsystem.h` |
| **Analytics (UBA)** | Vendored GoWind UBA Unreal SDK plugin + optional config facade (no-op when disabled) | `Plugins/Uba/`, `Common/GTAnalyticsSubsystem.h` |
| **Pure-C++ Slate UI** | Main HUD / Game Hall, System Menu, Settings Panel, Debug HUD, Loading Overlay | `Public/UI/GTMainHudWidget.h`, `GTSystemMenuWidget.h`, `GTSettingsPanelWidget.h`, `GTDebugHudWidget.h`, `GTLoadingOverlayWidget.h` |
| **Editor Tools** | `GameTemplate` main menu: Diagnostics, Clear HotUpdate Cache, Clear Save Slot 0, Open `Saved/` | `Source/UnrealGameTemplateEditor/` |
| **Sample (Removable)** | Minimal score/save/EventBus/UBA example | `Core/GTSampleGameSubsystem.h` |
| **Tests & Tooling** | 13 UE Automation Tests, CI, build, test, package, smoke, deploy, local HTTP server, game scaffold | `Private/Tests/GTCoreTests.cpp`, `tools/*` |

---

## Directory Structure

```text
UnrealGameTemplate/
├── UnrealGameTemplate.uproject
├── Config/
│   ├── DefaultEngine.ini              # Default GameInstance & GameMode
│   ├── DefaultGame.ini                # Project version, UBA & HotUpdate settings
│   ├── DefaultEditor.ini
│   └── DefaultInput.ini
├── Content/
│   └── Games/
│       └── games.json                 # Single-game / multi-game manifest
├── Plugins/
│   └── Uba/                           # Vendored GoWind UBA Unreal SDK (UE 5.9 ready)
│       ├── Uba.uplugin
│       ├── core/                      # Pure C++17 core
│       └── Source/Uba/                # UE module wrapper & UUbaSubsystem
├── Source/
│   ├── UnrealGameTemplate.Target.cs
│   ├── UnrealGameTemplateEditor.Target.cs
│   ├── UnrealGameTemplate/
│   │   ├── Public/{Common,Core,UI}/
│   │   └── Private/{Common,Core,UI,Tests}/
│   └── UnrealGameTemplateEditor/      # Editor-only menu & diagnostics module
├── tools/
│   ├── ci.ps1                         # Build + Tests + Smoke test
│   ├── build.ps1                      # UBT build wrapper
│   ├── test.ps1                       # UE Automation test runner
│   ├── package.ps1                    # RunUAT BuildCookRun packager
│   ├── player_smoke.py                # Headless smoke test (editor -game or --exe)
│   ├── deploy.py                      # Stage games.json (+ HMAC-SHA1 .sig) to ServerData/
│   ├── serve_hotupdate.py             # Local static HTTP server (127.0.0.1:8080)
│   └── new_game.py                    # Scaffold a new game entry
└── docs/
    ├── GETTING_STARTED.md             # Full setup, run, packaging & troubleshooting guide
    ├── GAME_DEV.md                    # Subsystem API cookbook & conventions
    ├── HOTUPDATE_GUIDE.md             # Manifest hot-update, HMAC signing & ChunkDownloader
    └── UBA_GUIDE.md                   # GoWind UBA SDK setup & usage
```

---

## Single-Game vs Multi-Game Mode

| Mode | Enabled entries in `games.json` | HUD Badge |
|---|---|---|
| Single-Game | `<= 1` | `[Single]` |
| Multi-Game Matrix | `> 1` | `[Matrix]` |

Start with one entry (`main`). Adding a second entry via `tools/new_game.py` automatically switches the template to matrix mode.

---

## Launch Arguments & Controls

| Argument / Key | Effect |
|---|---|
| `-game` | Run standalone window directly via `UnrealEditor.exe` (no cook needed) |
| `-debug-hud` | Show the non-blocking FPS / Memory / Active Game overlay on startup |
| `-smoke-test` | Validate `games.json` after engine start and exit (`0` = pass, `1` = fail) |
| `Esc` | Toggle System Menu (pauses/resumes the game) |
| `F1` | Toggle Debug HUD overlay |

---

## Documentation

- [docs/GETTING_STARTED.md](docs/GETTING_STARTED.md) — Environment setup, building, testing, packaging, adding games, and troubleshooting
- [docs/GAME_DEV.md](docs/GAME_DEV.md) — Complete C++ usage guide for every subsystem, `games.json` schema, and UI/cleanup conventions
- [docs/HOTUPDATE_GUIDE.md](docs/HOTUPDATE_GUIDE.md) — Remote manifest updates, HMAC-SHA1 verification, local server simulation, and `ChunkDownloader`
- [docs/UBA_GUIDE.md](docs/UBA_GUIDE.md) — GoWind UBA Unreal SDK configuration, API examples, and UE 5.9 integration notes

---

## Requirements

- **Unreal Engine 5.9** (default path in scripts: `D:\Programs\Epic Games\UE_5.9`; override with `-EngineRoot` / `--engine`)
- **Visual Studio 2022 / 2026** with C++ game development workload (MSVC)
- **Python 3** (required only for `tools/new_game.py`, `tools/deploy.py`, `tools/serve_hotupdate.py`, and `tools/player_smoke.py`)

---

## License

See repository license terms or adapt freely for your Unreal Engine 5.9 projects.
