# 环境准备与快速开始

## 依赖

- Unreal Engine **5.9**（默认路径 `D:\Programs\Epic Games\UE_5.9`）
- Visual Studio 2022 / 2026（含 MSVC C++ 工具链）
- Python 3（仅 `tools/new_game.py`、`tools/serve_hotupdate.py` 需要）

## 1. 编译

```powershell
.\tools\build.ps1
```

如果引擎装在其他目录：

```powershell
.\tools\build.ps1 -EngineRoot "你的UE路径"
```

## 2. 运行单元测试

```powershell
.\tools\test.ps1
```

测试报告输出至 `Saved/AutomationReports/`。

## 3. 打开编辑器

双击 `UnrealGameTemplate.uproject` 即可打开（`EngineAssociation` 已设为 `5.9`）。

## 4. 启动参数

- `-smoke-test`：启动时校验 `games.json` 清单，通过以退出码 `0` 退出，失败以 `1` 退出。
- `-debug-hud`：显示左上角 Slate 调试 HUD（FPS / 物理内存 / 当前游戏 ID 与版本）。

## 5. 新增子游戏

```powershell
python .\tools\new_game.py racing "极速赛车" --name-en "Speed Racing"
```

会在 `Content/Games/games.json` 追加条目并生成 `Content/Games/racing/{Maps,Blueprints,Audio,UI}` 目录。
