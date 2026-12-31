# Hot-Update, Manifest Signing & ChunkDownloader Guide

**UnrealGameTemplate** provides two complementary update mechanisms:
1. **Remote `games.json` manifest management** (`UGTUpdateManagerSubsystem` + `FGTRegistrySignature`) — lightweight, atomic, with HMAC-SHA1 verification and `minAppVersion` gating.
2. **Per-game Pak/Chunk delivery** (`UGTChunkUpdateSubsystem`) — wraps UE 5.9's built-in `ChunkDownloader` plugin for on-demand chunk download and mounting.

---

## 1. Configuration (`Config/DefaultGame.ini`)

```ini
[/Script/UnrealGameTemplate.GTHotUpdateSettings]
Environment=dev
DevServerUrl=http://127.0.0.1:8080
TestServerUrl=http://127.0.0.1:8080
ProdServerUrl=https://cdn.example.com
ManifestPath=Games/games.json
SignatureSecret=
RequestTimeoutSeconds=10.0
```

| Field | Description |
|---|---|
| `Environment` | Active endpoint: `dev`, `test`, or `prod`. Switchable at runtime via `SetEnvironment()`. |
| `ManifestPath` | Relative URL appended to the active server URL. |
| `SignatureSecret` | If empty, signature checks are skipped. If set, `X-Manifest-Signature` is verified with RFC 2104 HMAC-SHA1 (constant-time compare). |
| `RequestTimeoutSeconds` | HTTP GET timeout in seconds. |

> **Security**: Do not commit production `SignatureSecret` values to source control. Inject them via local override configs or CI secrets.

---

## 2. Local Testing Workflow

```powershell
# 1) Stage Content/Games/games.json into ServerData/ (with optional HMAC-SHA1 .sig file)
python .\tools\deploy.py --secret my-dev-secret

# 2) Start the local static HTTP server on http://127.0.0.1:8080
python .\tools\serve_hotupdate.py
```

In C++:

```cpp
if (UGTUpdateManagerSubsystem* Update = GetGameInstance()->GetSubsystem<UGTUpdateManagerSubsystem>())
{
    Update->OnManifestUpdated.AddDynamic(this, &UMyClass::HandleManifestUpdated);
    Update->OnUpdateError.AddDynamic(this, &UMyClass::HandleUpdateError);
    Update->FetchRemoteManifest();
}
```

---

## 3. Manifest Resolution & Fallback Order

On startup, `UGTGameInstance::Init()` calls `LoadCachedOrBundledManifest()`:

1. `Saved/HotUpdate/games.json` — validated cached manifest (atomic write with `.bak` recovery if primary is corrupted).
2. `Content/Games/games.json` — bundled fallback inside the project.

If a remote manifest fails signature verification, JSON parsing, duplicate-ID validation, or the `minAppVersion` SemVer gate, it is **rejected without touching the existing cache**.

---

## 4. Per-Game Chunks (`UGTChunkUpdateSubsystem`)

Entries in `games.json` with `chunkId > 0` can be downloaded and mounted on demand:

```cpp
if (UGTChunkUpdateSubsystem* Chunks = GetGameInstance()->GetSubsystem<UGTChunkUpdateSubsystem>())
{
    if (Chunks->InitializeDownloader(TEXT("Windows"), TEXT("1.0.0")))
    {
        Chunks->UpdateBuildManifest(TEXT("1.0.0"));
        Chunks->MountChunk(Entry.ChunkId); // Chunk 0 succeeds immediately (bundled)
    }
}
```

Use `Chunks->GetLoadingProgress()` to drive `SGTLoadingOverlayWidget` (returns `0.0` to `1.0`).

---

## 5. Cache Cleanup

- In the Editor: **`GameTemplate -> Clear HotUpdate Cache`**.
- In C++: `Update->ClearHotUpdateCache()`.
- On disk: delete `Saved/HotUpdate/`.
