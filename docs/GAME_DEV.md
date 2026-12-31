# Game Development Guide & Subsystem Cookbook

All runtime systems in **UnrealGameTemplate** are exposed as UE 5.9 `UGameInstanceSubsystem` (or `UWorldSubsystem` for object pooling) classes, accessible from both C++ and Blueprints.

---

## 1. Obtaining Subsystems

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
auto* Update    = GI->GetSubsystem<UGTUpdateManagerSubsystem>();
auto* Chunks    = GI->GetSubsystem<UGTChunkUpdateSubsystem>();
auto* Analytics = GI->GetSubsystem<UGTAnalyticsSubsystem>();

// World-scoped object pool
auto* Pool      = GetWorld()->GetSubsystem<UGTObjectPoolSubsystem>();
```

---

## 2. Multi-Slot Atomic Saves (`UGTSaveSubsystem`)

Slots `0..99` map to:
- Slot `0` (default): `Saved/SaveGames/{key}.json`
- Slot `N` (`1..99`): `Saved/SaveGames/slot_{N}/{key}.json`

Every write uses `FGTAtomicFile`: writes to `.tmp`, copies the previous file to `.bak`, and atomically replaces the target. If the primary file is missing or unreadable, reads automatically recover from `.bak`.

```cpp
// Basic save / load on active slot
SaveSys->SaveString(TEXT("progress"), TEXT("{\"level\":3}"));

FString Json;
if (SaveSys->LoadString(TEXT("progress"), Json))
{
    // parse Json
}

// Switch active slot (persists active_slot.txt and broadcasts OnSlotChanged)
SaveSys->SwitchSlot(1);

// Optional AES-256 encryption (legacy plaintext files remain readable)
SaveSys->SetEncryptionKey(TEXT("my-local-passphrase"));

// Versioned save with step-by-step migration
SaveSys->SaveVersioned(TEXT("player"), TEXT("{\"hp\":100}"), 1);

FString Migrated;
SaveSys->LoadVersioned(TEXT("player"), 3, Migrated,
    [](int32 FromVersion, FString& InOutJson)
    {
        // Upgrade FromVersion -> FromVersion + 1
        return true;
    });
```

---

## 3. Player Settings (`UGTPlayerSettingsSubsystem`)

Stored globally in `Saved/SaveGames/player_settings.json` (independent of save slot). Changes immediately save atomically and broadcast `OnSettingsChanged`.

```cpp
Settings->SetMusicEnabled(true);
Settings->SetSfxEnabled(true);
Settings->SetVibrationEnabled(false);
Settings->SetVolumes(0.6f, 1.0f);
Settings->SetTargetFrameRate(120); // Clamped to 30..240 and applied via GEngine->SetMaxFPS
Settings->SetLanguage(TEXT("en"));
```

---

## 4. Localization (`UGTLocalizationSubsystem`)

Lookup fallback order: `CurrentLanguage` → `zh-CN` → `Key` itself (missing keys are immediately visible and never crash).

```cpp
Loc->SetEntry(TEXT("zh-CN"), TEXT("hud.play"), TEXT("开始"));
Loc->SetEntry(TEXT("en"), TEXT("hud.play"), TEXT("Play"));

FString Label = Loc->Get(TEXT("hud.play"));
Loc->ToggleLanguage(); // Switches between zh-CN and en, persists via PlayerSettings
```

---

## 5. Decoupled Event Bus (`UGTEventBusSubsystem`)

Snapshot iteration makes it safe to subscribe or unsubscribe inside a callback.

```cpp
FDelegateHandle Handle = EventBus->Subscribe(
    TEXT("Player.ScoreChanged"),
    FGTEventHandler::CreateLambda([](FName Name, const FString& Payload)
    {
        UE_LOG(LogTemp, Log, TEXT("%s -> %s"), *Name.ToString(), *Payload);
    }));

EventBus->Publish(TEXT("Player.ScoreChanged"), TEXT("42"));
EventBus->Unsubscribe(TEXT("Player.ScoreChanged"), Handle);
```

---

## 6. Pause & Background Auto-Pause (`UGTGamePauseSubsystem`)

Subscribes to `FCoreDelegates::ApplicationWillDeactivateDelegate` and pauses automatically when the app moves to the background. Returning to the foreground does **not** auto-resume — the player resumes explicitly via the System Menu.

```cpp
Pause->Pause();
Pause->Resume();
Pause->Toggle();
Pause->SetAutoPauseOnBackground(true);
```

---

## 7. Exit Cleanup Scope (`UGTGameScopeSubsystem`)

Register runtime-created actors and non-UObject cleanup callbacks so leaving a game cleanly disposes everything in LIFO order:

```cpp
Scope->TrackActor(SpawnedManagerActor);
Scope->OnDispose([this]()
{
    // Runs before tracked actors are destroyed (LIFO)
});
```

`UGTGameFlowSubsystem::ReturnToHall()` automatically runs:
1. `Pause->Resume()`
2. `EventBus->ClearAll()`
3. `Scope->DisposeAll()` (LIFO callbacks, then destroy tracked actors)
4. `Analytics->Flush()`

---

## 8. Audio (`UGTAudioSubsystem`)

Automatically linked to `UGTPlayerSettingsSubsystem`: turning Music off mutes BGM, and turning SFX off skips `PlaySFX`.

```cpp
Audio->PlayBGM(MyMusicWave, 0.5f);
Audio->StopBGM(0.5f);
Audio->PlaySFX(MyClickCue, 1.0f);
```

---

## 9. Actor Object Pool (`UGTObjectPoolSubsystem`)

```cpp
Pool->Prewarm(ProjectileClass, 16);
AActor* Proj = Pool->Get(ProjectileClass, SpawnTransform);
Pool->Release(Proj); // Hides, disables collision & tick, returns to pool
```

---

## 10. Game Registry Schema (`Content/Games/games.json`)

```json
{
  "schemaVersion": 1,
  "minAppVersion": "1.0.0",
  "games": [
    {
      "id": "main",
      "name": "主游戏",
      "nameEn": "Main Game",
      "version": "1.0.0",
      "entryMap": "/Engine/Maps/Templates/OpenWorld",
      "description": "Default entry game.",
      "chunkId": 0,
      "enabled": true
    }
  ]
}
```

- `id`: required, unique, lowercase letters/digits/underscores.
- `minAppVersion`: optional SemVer gate checked by `UGTUpdateManagerSubsystem::ApplyManifestJson()`.
- `chunkId`: `0` = bundled in base package; `> 0` = downloadable via `UGTChunkUpdateSubsystem`.

---

## 11. Removing the Sample Game

`UGTSampleGameSubsystem` is only a demonstration. To remove it:
1. Delete `Source/UnrealGameTemplate/Public/Core/GTSampleGameSubsystem.h` and `Private/Core/GTSampleGameSubsystem.cpp`.
2. Remove the `Sample Score` section from `GTMainHudWidget.cpp` and the `ReloadFromActiveSlot()` call from `GTSettingsPanelWidget.cpp`.
3. Rebuild with `.\tools\build.ps1`.
