# 玩法开发约定

## 1. 获取子系统

大部分能力都以 `UGameInstanceSubsystem` 形式提供，在任意 C++ 或蓝图位置获取：

```cpp
UGameInstance* GI = GetGameInstance();
auto* SaveSys   = GI->GetSubsystem<UGTSaveSubsystem>();
auto* EventBus  = GI->GetSubsystem<UGTEventBusSubsystem>();
auto* Flow      = GI->GetSubsystem<UGTGameFlowSubsystem>();
auto* Pause     = GI->GetSubsystem<UGTGamePauseSubsystem>();
auto* Scope     = GI->GetSubsystem<UGTGameScopeSubsystem>();
auto* Audio     = GI->GetSubsystem<UGTAudioSubsystem>();
auto* Loc       = GI->GetSubsystem<UGTLocalizationSubsystem>();
auto* Settings  = GI->GetSubsystem<UGTPlayerSettingsSubsystem>();
auto* Analytics = GI->GetSubsystem<UGTAnalyticsSubsystem>();
```

对象池是 `UWorldSubsystem`：

```cpp
auto* Pool = GetWorld()->GetSubsystem<UGTObjectPoolSubsystem>();
Pool->Prewarm(ProjectileClass, 16);
AActor* Proj = Pool->Get(ProjectileClass, SpawnTransform);
Pool->Release(Proj);
```

## 2. 存档（UGTSaveSubsystem）

- 默认槽位 `0`：`Saved/SaveGames/{key}.json`
- 槽位 `N`（1..99）：`Saved/SaveGames/slot_{N}/{key}.json`
- 所有写入都经过 `FGTAtomicFile`（`.tmp` 写入 → 旧文件备份 `.bak` → 原子替换）
- 如需防随手篡改，启动后调用 `SaveSys->SetEncryptionKey(TEXT("your-key"))`
- 结构升级用 `SaveVersioned` / `LoadVersioned` + 迁移回调

## 3. 退出清场（UGTGameScopeSubsystem）

在玩法中动态创建的跨关 Actor 或需要释放的非 UObject 资源，统一登记进 `UGTGameScopeSubsystem`：

```cpp
Scope->TrackActor(MyRuntimeActor);
Scope->OnDispose([this]() { /* cleanup */ });
```

`Flow->ReturnToHall()` 会自动：恢复暂停 → 清空事件总线 → 执行 `OnDispose`（LIFO）→ 销毁已登记 Actor → 冲刷 UBA 埋点。

## 4. 移除示例玩法

`GTSampleGameSubsystem` 仅用于演示组合用法，业务项目可直接删除 `Public/Core/GTSampleGameSubsystem.h` 和 `Private/Core/GTSampleGameSubsystem.cpp`，框架其他部分不依赖它。
