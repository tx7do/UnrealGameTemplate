# UnrealGameTemplate（UE 5.9 游戏工程模板）

参考 `D:\UnityProject\UnityGameTemplate` 设计并原生适配 **Unreal Engine 5.9 C++** 的游戏工程模板，内置 **GoWind UBA Unreal SDK** 插件。

拿到手就是一个具备存档、音频、事件总线、对象池、暂停、多语言、系统菜单、调试 HUD、游戏清单、自动化测试与 UBA 埋点的工程框架。

> 容器模型：同一套代码既支持「单游戏」也支持「多游戏矩阵」，靠 `Content/Games/games.json` 的条目数切换。

## 30 秒开始

```powershell
# 1) 编译 Editor 目标
.\tools\build.ps1

# 2) 运行核心单元测试（UE Automation Tests）
.\tools\test.ps1

# 3) 新增一个子游戏条目
python .\tools\new_game.py mygame "我的游戏" --name-en "My Game"
```

## 与 UnityGameTemplate 的能力对照

| 能力 | 位置 |
|------|------|
| 游戏启动容器（`--smoke-test` / `--debug-hud`） | `Source/UnrealGameTemplate/Public/Core/GTGameInstance.h` |
| 游戏清单（单游戏/多游戏矩阵） | `Content/Games/games.json` + `Core/GTGameRegistry.h` |
| 关卡切换 / 重开 / 返回大厅 | `Core/GTGameFlowSubsystem.h` |
| 多档存档（0..99 槽、原子写、`.bak` 恢复、版本迁移、可选 AES-256） | `Core/GTSaveSubsystem.h` |
| 原子文件写与备份恢复 | `Common/GTAtomicFile.h` |
| 语义化版本比较 | `Common/GTVersionUtils.h` |
| MD5 / SHA1 / AES-256 工具 | `Common/GTCryptoUtils.h` |
| 字节 / 时长格式化 | `Common/GTFormatUtil.h` |
| BGM / SFX 音频（联动玩家设置） | `Core/GTAudioSubsystem.h` |
| 暂停（含切后台自动暂停，回前台不自动恢复） | `Core/GTGamePauseSubsystem.h` |
| 退出清场作用域（LIFO 清理回调 + Actor 销毁） | `Core/GTGameScopeSubsystem.h` |
| 事件总线（`FName` 解耦，快照遍历安全） | `Core/GTEventBusSubsystem.h` |
| Actor 对象池 | `Core/GTObjectPoolSubsystem.h` |
| 全局玩家设置（跨槽共享、原子落盘） | `Common/GTPlayerSettingsSubsystem.h` |
| 多语言（`zh-CN` / `en` 内置表 + 兜底） | `Common/GTLocalizationSubsystem.h` |
| 纯 C++ Slate UI（无 `.uasset` 依赖） | `Public/UI/GTSystemMenuWidget.h`、`GTDebugHudWidget.h`、`GTLoadingOverlayWidget.h` |
| GoWind UBA 埋点插件 + 门面子系统 | `Plugins/Uba/` + `Common/GTAnalyticsSubsystem.h` |
| 最小可玩示例（可随时删除） | `Core/GTSampleGameSubsystem.h` |
| UE Automation 单元测试 | `Private/Tests/GTCoreTests.cpp` |
| 脚手架与本地静态服 | `tools/new_game.py`、`tools/serve_hotupdate.py`、`tools/build.ps1`、`tools/test.ps1` |

## 目录结构

```
UnrealGameTemplate/
├── UnrealGameTemplate.uproject
├── Config/
│   ├── DefaultEngine.ini        # GameInstanceClass 指向 UGTGameInstance
│   └── DefaultGame.ini          # 项目版本、UBA 配置、热更环境地址
├── Content/
│   └── Games/games.json         # 单游戏/多游戏清单
├── Plugins/
│   └── Uba/                     # GoWind UBA Unreal SDK（自 D:\GoProject\go-wind-uba\sdk\unreal\uba 集成）
│       ├── Uba.uplugin
│       ├── core/                # 纯 C++17 核心层
│       └── Source/Uba/          # UE 模块壳与 UUbaSubsystem
├── Source/
│   ├── UnrealGameTemplate.Target.cs
│   ├── UnrealGameTemplateEditor.Target.cs
│   └── UnrealGameTemplate/
│       ├── Public/Common|Core|UI/
│       └── Private/Common|Core|UI|Tests/
├── tools/
│   ├── build.ps1
│   ├── test.ps1
│   ├── new_game.py
│   └── serve_hotupdate.py
└── docs/
    ├── GETTING_STARTED.md
    ├── GAME_DEV.md
    └── UBA_GUIDE.md
```

## 文档

- [docs/GETTING_STARTED.md](docs/GETTING_STARTED.md) — 编译、测试、运行与启动参数
- [docs/GAME_DEV.md](docs/GAME_DEV.md) — 子系统用法与开发约定
- [docs/UBA_GUIDE.md](docs/UBA_GUIDE.md) — GoWind UBA 埋点配置与接入指南
