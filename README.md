# UnrealGameTemplate（UE 5.9 游戏工程模板）

参考 `D:\UnityProject\UnityGameTemplate` 设计并原生适配 **Unreal Engine 5.9 C++** 的游戏工程模板，内置 **GoWind UBA Unreal SDK** 插件。

拿到手就是一个可直接运行的框架：含默认主界面大厅、系统菜单、独立设置面板、调试 HUD、多档原子存档、音频、事件总线、对象池、暂停、多语言、清单热更/签名校验、自动化测试与 UBA 埋点。

> 容器模型：同一套代码既支持「单游戏」也支持「多游戏矩阵」，靠 `Content/Games/games.json` 的条目数切换。

## 30 秒开始

```powershell
# 1) 一键 CI（编译 + 13 项自动化测试 + 冒烟自检）
.\tools\ci.ps1

# 2) 直接启动独立窗口（带主界面/大厅 HUD，Esc 系统菜单，F1 调试 HUD）
& "D:\Programs\Epic Games\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe" `
  "D:\GameCode\UnrealGameTemplate\UnrealGameTemplate.uproject" -game

# 3) 新增一个子游戏条目
python .\tools\new_game.py mygame "我的游戏" --name-en "My Game"
```

## 能力总览

| 能力 | 位置 |
|------|------|
| 游戏启动容器（`-smoke-test` / `-debug-hud`） | `Source/UnrealGameTemplate/Public/Core/GTGameInstance.h` |
| 默认 GameMode / PlayerController（鼠标 + `Esc` / `F1`） | `Core/GTGameMode.h`、`Core/GTPlayerController.h` |
| 游戏清单（单游戏/多游戏矩阵） | `Content/Games/games.json` + `Core/GTGameRegistry.h` |
| 热更环境配置与远程清单更新管理 | `Core/GTUpdateManagerSubsystem.h` |
| 清单 HMAC-SHA1 完整性签名校验 | `Common/GTRegistrySignature.h` |
| 关卡切换 / 重开 / 返回大厅（自动挂加载遮罩） | `Core/GTGameFlowSubsystem.h` |
| 多档存档（0..99 槽、原子写、`.bak` 恢复、版本迁移、可选 AES-256） | `Core/GTSaveSubsystem.h` |
| 原子文件写与备份恢复 / 版本比较 / 加解密 / 格式化 | `Common/GTAtomicFile.h`、`GTVersionUtils.h`、`GTCryptoUtils.h`、`GTFormatUtil.h` |
| BGM / SFX 音频（联动玩家设置） | `Core/GTAudioSubsystem.h` |
| 暂停（含切后台自动暂停，回前台不自动恢复） | `Core/GTGamePauseSubsystem.h` |
| 退出清场作用域（LIFO 清理回调 + Actor 销毁） | `Core/GTGameScopeSubsystem.h` |
| 事件总线（`FName` 解耦，快照遍历安全） | `Core/GTEventBusSubsystem.h` |
| Actor 对象池 | `Core/GTObjectPoolSubsystem.h` |
| 全局玩家设置（跨槽共享、原子落盘） | `Common/GTPlayerSettingsSubsystem.h` |
| 多语言（`zh-CN` / `en` 内置表 + 兜底） | `Common/GTLocalizationSubsystem.h` |
| 纯 C++ Slate UI（零 `.uasset` 依赖） | `Public/UI/GTMainHudWidget.h`、`GTSystemMenuWidget.h`、`GTSettingsPanelWidget.h`、`GTDebugHudWidget.h`、`GTLoadingOverlayWidget.h` |
| GoWind UBA 埋点插件 + 门面子系统 | `Plugins/Uba/` + `Common/GTAnalyticsSubsystem.h` |
| 最小可玩示例（可随时删除） | `Core/GTSampleGameSubsystem.h` |
| UE Automation 单元测试（13 项全绿） | `Private/Tests/GTCoreTests.cpp` |
| 构建 / 测试 / 冒烟 / 部署 / 本地静态服 / 脚手架 | `tools/ci.ps1`、`build.ps1`、`test.ps1`、`player_smoke.py`、`deploy.py`、`serve_hotupdate.py`、`new_game.py` |

## 文档

- [docs/GETTING_STARTED.md](docs/GETTING_STARTED.md) — 编译、测试、运行与启动参数
- [docs/GAME_DEV.md](docs/GAME_DEV.md) — 子系统用法与开发约定
- [docs/HOTUPDATE_GUIDE.md](docs/HOTUPDATE_GUIDE.md) — 清单热更、环境切换与 HMAC-SHA1 签名校验
- [docs/UBA_GUIDE.md](docs/UBA_GUIDE.md) — GoWind UBA 埋点配置与接入指南
