# UnrealGameTemplate（UE 5.9 游戏工程模板）

[English](README.md) | **简体中文** | [日本語](README.ja.md)

基于 **Unreal Engine 5.9 C++** 的游戏工程模板，采用清晰的 `UGameInstanceSubsystem` 架构与纯 C++ Slate UI（零二进制 `.uasset` 依赖），开箱内置多档原子存档、多语言、远程清单热更与 HMAC-SHA1 签名校验、`ChunkDownloader` 分包封装、编辑器工具菜单、自动化 CI/冒烟脚本，以及 **GoWind UBA Unreal SDK**。

> **容器模型**：同一套代码同时支持「单游戏」与「多游戏矩阵」，只需修改 `Content/Games/games.json` 中启用的条目数即可切换，无需改动 C++ 代码。

---

## 目录

- [快速开始](#快速开始)
- [内置能力一览](#内置能力一览)
- [目录结构](#目录结构)
- [单游戏 vs 多游戏模式](#单游戏-vs-多游戏模式)
- [启动参数与快捷键](#启动参数与快捷键)
- [文档导航](#文档导航)
- [环境要求](#环境要求)

---

## 快速开始

### 1. 一键运行 CI（编译 + 13 项单测 + 冒烟自检）

```powershell
.\tools\ci.ps1
```

CI 会依次执行：
1. `tools\build.ps1` — 编译 `UnrealGameTemplateEditor`（Win64 Development）
2. `tools\test.ps1` — 运行全部 **13 项 UE Automation 单元测试**（`GameTemplate.*`）
3. `tools\player_smoke.py` — 执行无头 `-game -smoke-test -NullRHI` 并校验退出码为 `0`

### 2. 直接启动预览（无需 Cook）

```powershell
& "D:\Programs\Epic Games\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe" `
  "D:\GameCode\UnrealGameTemplate\UnrealGameTemplate.uproject" -game
```

启动后立即可见：
- **顶部栏**：模式标识（`[Single]` / `[Matrix]`）、存档槽切换（`Slot 0/1/2`）、语言切换（`zh-CN` / `en`）、调试 HUD 开关（`F1`）、系统菜单（`Esc`）。
- **左下角**：从 `Content/Games/games.json` 读取的游戏大厅清单，以及可随时移除的示例玩法卡片（`+1 Score`、`Reset`、`Restart`）。
- **系统菜单**：支持「继续游戏」、「设置面板」（音乐、音效、震动、帧率 `30/60/120`、语言、清空当前存档槽）和「返回大厅」二次确认弹窗。

### 3. 新增子游戏条目

```powershell
python .\tools\new_game.py racing "极速赛车" --name-en "Speed Racing"
```

会自动在 `Content/Games/games.json` 追加条目并递增 `chunkId`，同时生成 `Content/Games/racing/{Maps,Blueprints,Audio,UI}` 目录。

### 4. 打包独立 Windows `.exe`

```powershell
.\tools\package.ps1
python .\tools\player_smoke.py --exe .\Build\Windows\UnrealGameTemplate.exe
```

---

## 内置能力一览

| 分类 | 能力 | 关键文件 |
|---|---|---|
| **启动与输入** | `GameInstance` 容器（`-smoke-test` / `-debug-hud`）、默认 `GameMode` / `PlayerController`（`Esc` / `F1`） | `Core/GTGameInstance.h`、`GTGameMode.h`、`GTPlayerController.h` |
| **游戏清单** | `games.json` 解析、单游戏/矩阵判定、重复 ID 校验 | `Content/Games/games.json`、`Core/GTGameRegistry.h` |
| **流程与遮罩** | 关卡切换、重开、返回大厅、自动加载遮罩 | `Core/GTGameFlowSubsystem.h` |
| **存档系统** | 多档槽位（`0..99`）、`.tmp`→`.bak` 原子写与恢复、版本迁移、可选 AES-256 | `Core/GTSaveSubsystem.h`、`Common/GTAtomicFile.h`、`Common/GTCryptoUtils.h` |
| **玩家设置** | 音乐、音效、震动、帧率上限（`30–240`）、语言（跨槽共享） | `Common/GTPlayerSettingsSubsystem.h` |
| **多语言** | 轻量文案表 + 兜底顺序（当前语言 → `zh-CN` → key），内置 `zh-CN`/`en` | `Common/GTLocalizationSubsystem.h` |
| **通用工具** | SemVer 解析/比较、MD5/SHA-1/AES-256、字节/时长格式化 | `Common/GTVersionUtils.h`、`GTCryptoUtils.h`、`GTFormatUtil.h` |
| **玩法基础设施** | 快照安全事件总线、切后台自动暂停、LIFO 退出清场作用域、Actor 对象池、音频（联动设置） | `Core/GTEventBusSubsystem.h`、`GTGamePauseSubsystem.h`、`GTGameScopeSubsystem.h`、`GTObjectPoolSubsystem.h`、`GTAudioSubsystem.h` |
| **热更与签名** | `dev`/`test`/`prod` 环境切换、HTTP 拉取清单、RFC 2104 HMAC-SHA1 校验、`minAppVersion` 门禁、原子缓存与兜底 | `Core/GTUpdateManagerSubsystem.h`、`Common/GTRegistrySignature.h` |
| **分包下载** | `ChunkDownloader` 封装（按 `chunkId` 下载与挂载） | `Core/GTChunkUpdateSubsystem.h` |
| **UBA 埋点** | 内置 GoWind UBA Unreal SDK 插件 + 门面子系统（默认关闭，未配置 no-op） | `Plugins/Uba/`、`Common/GTAnalyticsSubsystem.h` |
| **纯 C++ Slate UI** | 主界面/大厅、系统菜单、设置面板、调试 HUD、加载遮罩 | `Public/UI/GTMainHudWidget.h`、`GTSystemMenuWidget.h`、`GTSettingsPanelWidget.h`、`GTDebugHudWidget.h`、`GTLoadingOverlayWidget.h` |
| **编辑器工具** | 顶部菜单 `GameTemplate`：诊断体检、清理热更缓存、清理默认存档、打开 `Saved/` | `Source/UnrealGameTemplateEditor/` |
| **示例（可删）** | 最小加分/存档/事件总线/UBA 组合演示 | `Core/GTSampleGameSubsystem.h` |
| **测试与脚本** | 13 项 UE Automation 单元测试 + CI/编译/测试/打包/冒烟/部署/本地服务/脚手架 | `Private/Tests/GTCoreTests.cpp`、`tools/*` |

---

## 目录结构

```text
UnrealGameTemplate/
├── UnrealGameTemplate.uproject
├── Config/
│   ├── DefaultEngine.ini              # 默认 GameInstance 与 GameMode
│   ├── DefaultGame.ini                # 项目版本、UBA 与热更配置
│   ├── DefaultEditor.ini
│   └── DefaultInput.ini
├── Content/
│   └── Games/
│       └── games.json                 # 单游戏 / 多游戏清单
├── Plugins/
│   └── Uba/                           # GoWind UBA Unreal SDK（已适配 UE 5.9）
│       ├── Uba.uplugin
│       ├── core/                      # 纯 C++17 核心层
│       └── Source/Uba/                # UE 模块壳与 UUbaSubsystem
├── Source/
│   ├── UnrealGameTemplate.Target.cs
│   ├── UnrealGameTemplateEditor.Target.cs
│   ├── UnrealGameTemplate/
│   │   ├── Public/{Common,Core,UI}/
│   │   └── Private/{Common,Core,UI,Tests}/
│   └── UnrealGameTemplateEditor/      # 仅编辑器加载的菜单与诊断模块
├── tools/
│   ├── ci.ps1                         # 一键 CI（编译 + 测试 + 冒烟）
│   ├── build.ps1                      # UBT 编译脚本
│   ├── test.ps1                       # UE Automation 测试脚本
│   ├── package.ps1                    # RunUAT BuildCookRun 打包脚本
│   ├── player_smoke.py                # 冒烟自检（支持 -game 或 --exe）
│   ├── deploy.py                      # 部署 games.json 与可选 HMAC-SHA1 签名到 ServerData/
│   ├── serve_hotupdate.py             # 本地静态 HTTP 服务器（127.0.0.1:8080）
│   └── new_game.py                    # 新建子游戏脚手架
└── docs/
    ├── GETTING_STARTED.md             # 完整环境准备、运行、打包与排错教程
    ├── GAME_DEV.md                    # 子系统 C++ 代码示例与开发约定
    ├── HOTUPDATE_GUIDE.md             # 清单热更、HMAC 签名校验与 ChunkDownloader
    └── UBA_GUIDE.md                   # GoWind UBA SDK 接入与配置指南
```

---

## 单游戏 vs 多游戏模式

| 模式 | `games.json` 启用条目数 | 顶部栏标识 |
|---|---|---|
| 单游戏模式 | `<= 1` | `[Single]` |
| 多游戏矩阵模式 | `> 1` | `[Matrix]` |

---

## 启动参数与快捷键

| 参数 / 按键 | 作用 |
|---|---|
| `-game` | 通过 `UnrealEditor.exe` 直接启动独立游戏窗口（无需 cook） |
| `-debug-hud` | 启动时自动显示不拦截鼠标点击的调试 HUD（FPS / 内存 / 当前游戏） |
| `-smoke-test` | 引擎启动完成后校验 `games.json` 并退出（`0` 通过，`1` 失败） |
| `Esc` | 开关系统菜单（联动暂停/恢复游戏） |
| `F1` | 开关调试 HUD |

---

## 文档导航

- [docs/GETTING_STARTED.md](docs/GETTING_STARTED.md) — 环境搭建、编译、测试、打包、新增游戏与常见问题
- [docs/GAME_DEV.md](docs/GAME_DEV.md) — 全子系统 C++ 调用示例、`games.json` 字段说明与清场约定
- [docs/HOTUPDATE_GUIDE.md](docs/HOTUPDATE_GUIDE.md) — 远程清单热更、HMAC-SHA1 签名校验、本地服务与 `ChunkDownloader`
- [docs/UBA_GUIDE.md](docs/UBA_GUIDE.md) — GoWind UBA 埋点配置、调用示例与 UE 5.9 适配说明

---

## 环境要求

- **Unreal Engine 5.9**（脚本默认路径 `D:\Programs\Epic Games\UE_5.9`，可通过 `-EngineRoot` / `--engine` 覆盖）
- **Visual Studio 2022 / 2026**（含 MSVC C++ 游戏开发工作负载）
- **Python 3**（仅 `tools/new_game.py`、`deploy.py`、`serve_hotupdate.py`、`player_smoke.py` 需要）
