# GoWind UBA Unreal SDK Guide

This template vendors the **GoWind UBA** Unreal Engine SDK inside `Plugins/Uba/` (sourced from `D:\GoProject\go-wind-uba\sdk\unreal\uba`) and wraps it with `UGTAnalyticsSubsystem`.

---

## 1. Directory Layout

```text
Plugins/Uba/
├── Uba.uplugin
├── core/                      # Pure C++17 core (zero UE dependencies)
│   ├── uba_core.h
│   ├── uba_core.cpp
│   └── uba_core_test.cpp      # Standalone g++ test (excluded from UE build)
└── Source/Uba/
    ├── Uba.Build.cs           # bEnableExceptions = true, links HTTP & Json
    ├── Public/UbaSubsystem.h  # UEngineSubsystem facade (BlueprintCallable)
    └── Private/
        ├── UbaCoreUnity.cpp   # Compiles core/uba_core.cpp inside the UE module
        ├── UbaModule.cpp      # IMPLEMENT_MODULE(FDefaultModuleImpl, Uba)
        └── UbaSubsystem.cpp   # FHttpModule transport + Saved/Uba/device_id.txt
```

### UE 5.9 Compatibility Fixes Applied (also synced upstream)

1. `Uba.uplugin` — removed invalid `"Engine"` plugin dependency; set `"Installed": false`.
2. `Uba.Build.cs` — enabled `bEnableExceptions = true` (`uba_core.cpp` throws `std::invalid_argument`) and replaced non-standard `PrivateSourceFiles` with `Private/UbaCoreUnity.cpp`.
3. `UbaSubsystem.cpp` — updated `Http.CreateHttpRequest()` to `Http.CreateRequest()`.
4. `UbaSubsystem.h/.cpp` — moved `FUbaClientHolder` out of the anonymous namespace and switched to `TSharedPtr` with explicit constructor/destructor for UE `FVTableHelper` compatibility.
5. `UbaModule.cpp` — added missing `IMPLEMENT_MODULE(FDefaultModuleImpl, Uba)`.

---

## 2. Enable Analytics (`Config/DefaultGame.ini`)

Analytics is **disabled by default** — all calls on `UGTAnalyticsSubsystem` are safe no-ops when unconfigured.

```ini
[/Script/UnrealGameTemplate.GTUbaSettings]
bEnabled=true
Endpoint=http://localhost:5700
AppId=your_app_id
AppSecret=your_app_secret
Channel=dev
bDebug=true
```

---

## 3. Usage Examples (C++)

```cpp
if (UGTAnalyticsSubsystem* Analytics = GetGameInstance()->GetSubsystem<UGTAnalyticsSubsystem>())
{
    Analytics->Identify(10001);

    TMap<FString, FString> Props;
    Props.Add(TEXT("stage"), TEXT("1-1"));
    Analytics->Track(TEXT("level_pass"), Props, TEXT("gameplay"), 100, 1);

    TMap<FString, FString> Evidence;
    Evidence.Add(TEXT("reason"), TEXT("speed_hack_detected"));
    Analytics->TrackRisk(TEXT("anti_cheat"), TEXT("cheat"), TEXT("HIGH"), 90.0f, TEXT("Abnormal speed"), Evidence);

    // Clear user binding on logout
    Analytics->ResetUser();
}
```

In Blueprints, use either the **GameTemplate | Analytics** nodes (`UGTAnalyticsSubsystem`) or the **Uba** nodes (`UUbaSubsystem`).

---

## 4. Threading & Flush Guidelines

- `Track()` / `TrackRisk()` are thread-safe and enqueue events into memory for batched upload.
- `Flush()` is **synchronous** (matches the other GoWind UBA SDKs) — do **not** call it frequently on the game thread.
- Prefer flushing only on level transitions, `ReturnToHall()`, backgrounding, or shutdown (`UGTGameFlowSubsystem::ReturnToHall()` and `UGTAnalyticsSubsystem::Deinitialize()` handle this automatically).

---

## 5. Standalone Core Unit Test

The pure C++17 core can be tested independently without Unreal Engine:

```bash
cd Plugins/Uba
g++ -std=c++17 -Icore core/uba_core.cpp core/uba_core_test.cpp -o uba_tests && ./uba_tests
```
