# GoWind UBA 埋点接入指南

本模板已从 `D:\GoProject\go-wind-uba\sdk\unreal\uba` 集成 GoWind UBA Unreal SDK 到 `Plugins/Uba/`。

## 目录结构

```
Plugins/Uba/
├── Uba.uplugin
├── core/                      # 纯 C++17 核心层（零 UE 依赖）
│   ├── uba_core.h
│   ├── uba_core.cpp
│   └── uba_core_test.cpp      # 未纳入 UE 编译，仅作独立核心层测试参考
└── Source/Uba/
    ├── Uba.Build.cs           # 已开启 bEnableExceptions = true
    ├── Public/UbaSubsystem.h
    └── Private/
        ├── UbaCoreUnity.cpp   # 编译 core/uba_core.cpp
        └── UbaSubsystem.cpp   # FHttpModule 桥接（已修复为 CreateRequest()）
```

## 开启埋点

模板默认 **关闭** UBA 上报（未配置时 `UGTAnalyticsSubsystem` 全部调用自动降级为 no-op）。

在 `Config/DefaultGame.ini` 中配置（建议将真实密钥放到不入库的本地覆盖配置中）：

```ini
[/Script/UnrealGameTemplate.GTUbaSettings]
bEnabled=true
Endpoint=http://localhost:5700
AppId=your_app_id
AppSecret=your_app_secret
Channel=dev
bDebug=true
```

## 调用示例

```cpp
if (UGTAnalyticsSubsystem* Analytics = GetGameInstance()->GetSubsystem<UGTAnalyticsSubsystem>())
{
    TMap<FString, FString> Props;
    Props.Add(TEXT("stage"), TEXT("1-1"));
    Analytics->Track(TEXT("level_pass"), Props, TEXT("gameplay"), 100, 1);
}
```

## 同步注意点

- `UUbaSubsystem::Flush()` 为同步语义，请勿在游戏线程高频调用。
- 建议仅在关卡切换、返回大厅、退后台或退出时触发 `Flush()`（`UGTGameFlowSubsystem::ReturnToHall()` 与 `UGTAnalyticsSubsystem::Deinitialize()` 已自动处理）。
