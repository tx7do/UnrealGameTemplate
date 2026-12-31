# UnrealGameTemplate（UE 5.9 ゲーム開発テンプレート）

[English](README.md) | [简体中文](README.zh-CN.md) | **日本語**

**Unreal Engine 5.9 C++** 向けに設計された実用的なゲームプロジェクトテンプレートです。クリーンな `UGameInstanceSubsystem` 構成と純粋な C++ Slate UI（バイナリ `.uasset` 依存なし）をベースに、マルチスロットのアトミックセーブ、多言語対応、HMAC-SHA1 署名検証付きリモートマニフェスト更新、`ChunkDownloader` 統合、エディタツールメニュー、CI/スモークテストスクリプト、および **GoWind UBA Unreal SDK** を標準搭載しています。

> **コンテナモデル**：1 つのコードベースで「単一ゲーム」と「マルチゲームマトリクス」の両方に対応します。`Content/Games/games.json` の有効エントリ数を変えるだけで切り替わり、C++ の変更は不要です。

---

## 目次

- [クイックスタート](#クイックスタート)
- [収録機能](#収録機能)
- [ディレクトリ構成](#ディレクトリ構成)
- [シングルゲーム vs マルチゲーム](#シングルゲーム-vs-マルチゲーム)
- [起動引数とショートカット](#起動引数とショートカット)
- [ドキュメント](#ドキュメント)
- [動作要件](#動作要件)

---

## クイックスタート

### 1. CI パイプライン一括実行（ビルド + テスト + スモーク）

```powershell
.\tools\ci.ps1
```

以下を順番に実行します：
1. `tools\build.ps1` — `UnrealGameTemplateEditor`（Win64 Development）をビルド
2. `tools\test.ps1` — `GameTemplate.*` 配下の **13 件の UE Automation テスト**を実行
3. `tools\player_smoke.py` — ヘッドレス `-game -smoke-test -NullRHI` で終了コード `0` を確認

### 2. クックなしでそのまま起動

```powershell
& "D:\Programs\Epic Games\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe" `
  "D:\GameCode\UnrealGameTemplate\UnrealGameTemplate.uproject" -game
```

起動するとすぐに利用できます：
- **上部バー**：モード表示（`[Single]` / `[Matrix]`）、セーブスロット切替（`Slot 0/1/2`）、言語切替（`zh-CN` / `en`）、デバッグ HUD（`F1`）、システムメニュー（`Esc`）。
- **左下パネル**：`Content/Games/games.json` から読み込んだゲームロビー一覧と、削除可能なサンプルゲームカード（`+1 Score`、`Reset`、`Restart`）。
- **システムメニュー**：「再開」「設定パネル」（BGM・SFX・振動・FPS `30/60/120`・言語・現在のスロット削除）「ロビーへ戻る（2 段階確認）」を搭載。

### 3. 新しいゲームエントリを追加

```powershell
python .\tools\new_game.py racing "スピードレーシング" --name-en "Speed Racing"
```

`Content/Games/games.json` に新しい `chunkId` で追記し、`Content/Games/racing/{Maps,Blueprints,Audio,UI}` を作成します。

### 4. スタンドアロン Windows `.exe` をパッケージング

```powershell
.\tools\package.ps1
python .\tools\player_smoke.py --exe .\Build\Windows\UnrealGameTemplate.exe
```

---

## 収録機能

| カテゴリ | 機能 | 主なファイル |
|---|---|---|
| **ブートストラップ** | `GameInstance` コンテナ（`-smoke-test` / `-debug-hud`）、`GameMode`、`PlayerController`（`Esc`/`F1`） | `Core/GTGameInstance.h`, `GTGameMode.h`, `GTPlayerController.h` |
| **ゲームマニフェスト** | `games.json` パーサー、単一/マトリクス判定、重複 ID 検証 | `Content/Games/games.json`, `Core/GTGameRegistry.h` |
| **フロー & ローディング** | レベル遷移、リスタート、ロビー復帰、自動ローディングオーバーレイ | `Core/GTGameFlowSubsystem.h` |
| **セーブシステム** | マルチスロット（`0..99`）、`.tmp`→`.bak` アトミック書込・復旧、バージョン移行、任意 AES-256 暗号化 | `Core/GTSaveSubsystem.h`, `Common/GTAtomicFile.h`, `Common/GTCryptoUtils.h` |
| **プレイヤー設定** | BGM、SFX、振動、目標 FPS（`30–240`）、言語（スロット横断で共有） | `Common/GTPlayerSettingsSubsystem.h` |
| **多言語対応** | 軽量テーブル + フォールバック（現在言語 → `zh-CN` → キー）、`zh-CN`/`en` 内蔵 | `Common/GTLocalizationSubsystem.h` |
| **ユーティリティ** | SemVer 比較、MD5/SHA-1/AES-256、バイト/時間フォーマット | `Common/GTVersionUtils.h`, `GTCryptoUtils.h`, `GTFormatUtil.h` |
| **ゲーム基盤** | スナップショット安全なイベントバス、バックグラウンド自動一時停止、LIFO クリーンアップスコープ、Actor オブジェクトプール、設定連動オーディオ | `Core/GTEventBusSubsystem.h`, `GTGamePauseSubsystem.h`, `GTGameScopeSubsystem.h`, `GTObjectPoolSubsystem.h`, `GTAudioSubsystem.h` |
| **ホットアップデート** | `dev`/`test`/`prod` 環境切替、HTTP マニフェスト取得、RFC 2104 HMAC-SHA1 署名検証、`minAppVersion` ゲート、アトミックキャッシュ | `Core/GTUpdateManagerSubsystem.h`, `Common/GTRegistrySignature.h` |
| **チャンク配信** | `ChunkDownloader` プラグインラッパー（ゲーム単位のダウンロード/マウント） | `Core/GTChunkUpdateSubsystem.h` |
| **分析（UBA）** | GoWind UBA Unreal SDK プラグイン同梱 + 設定ファサード（未設定時は no-op） | `Plugins/Uba/`, `Common/GTAnalyticsSubsystem.h` |
| **純粋 C++ Slate UI** | メイン HUD / ロビー、システムメニュー、設定パネル、デバッグ HUD、ローディングオーバーレイ | `Public/UI/GTMainHudWidget.h`, `GTSystemMenuWidget.h`, `GTSettingsPanelWidget.h`, `GTDebugHudWidget.h`, `GTLoadingOverlayWidget.h` |
| **エディタツール** | 上部メニュー `GameTemplate`：診断チェック、キャッシュ削除、セーブ削除、`Saved/` を開く | `Source/UnrealGameTemplateEditor/` |
| **サンプル（削除可）** | スコア/セーブ/EventBus/UBA 連携の最小例 | `Core/GTSampleGameSubsystem.h` |
| **テスト & ツール** | 13 件の UE Automation テスト + CI/ビルド/テスト/パッケージ/スモーク/デプロイ/ローカルサーバー | `Private/Tests/GTCoreTests.cpp`, `tools/*` |

---

## ディレクトリ構成

```text
UnrealGameTemplate/
├── UnrealGameTemplate.uproject
├── Config/
│   ├── DefaultEngine.ini              # デフォルト GameInstance / GameMode
│   ├── DefaultGame.ini                # プロジェクトバージョン、UBA、ホットアップデート設定
│   ├── DefaultEditor.ini
│   └── DefaultInput.ini
├── Content/
│   └── Games/
│       └── games.json                 # シングル / マルチゲームマニフェスト
├── Plugins/
│   └── Uba/                           # GoWind UBA Unreal SDK（UE 5.9 対応済み）
│       ├── Uba.uplugin
│       ├── core/                      # 純粋 C++17 コア
│       └── Source/Uba/                # UE モジュール & UUbaSubsystem
├── Source/
│   ├── UnrealGameTemplate.Target.cs
│   ├── UnrealGameTemplateEditor.Target.cs
│   ├── UnrealGameTemplate/
│   │   ├── Public/{Common,Core,UI}/
│   │   └── Private/{Common,Core,UI,Tests}/
│   └── UnrealGameTemplateEditor/      # エディタ専用メニュー & 診断モジュール
├── tools/
│   ├── ci.ps1                         # 一括 CI（ビルド + テスト + スモーク）
│   ├── build.ps1                      # UBT ビルドスクリプト
│   ├── test.ps1                       # UE Automation テスト実行
│   ├── package.ps1                    # RunUAT BuildCookRun パッケージング
│   ├── player_smoke.py                # ヘッドレススモークテスト（-game / --exe）
│   ├── deploy.py                      # games.json（+ HMAC-SHA1 .sig）を ServerData/ に配置
│   ├── serve_hotupdate.py             # ローカル静的 HTTP サーバー（127.0.0.1:8080）
│   └── new_game.py                    # 新規ゲームスキャフォールド
└── docs/
    ├── GETTING_STARTED.md             # 環境構築、実行、パッケージ、トラブルシューティング
    ├── GAME_DEV.md                    # 全サブシステム C++ サンプルと開発規約
    ├── HOTUPDATE_GUIDE.md             # マニフェスト更新、HMAC 署名検証、ChunkDownloader
    └── UBA_GUIDE.md                   # GoWind UBA SDK 設定と利用ガイド
```

---

## シングルゲーム vs マルチゲーム

| モード | `games.json` の有効エントリ数 | 上部バー表示 |
|---|---|---|
| シングルゲーム | `<= 1` | `[Single]` |
| マルチゲームマトリクス | `> 1` | `[Matrix]` |

---

## 起動引数とショートカット

| 引数 / キー | 動作 |
|---|---|
| `-game` | `UnrealEditor.exe` からクックなしでスタンドアロン起動 |
| `-debug-hud` | 起動時にクリックを阻害しないデバッグ HUD を表示 |
| `-smoke-test` | 起動完了後に `games.json` を検証して終了（`0`=成功, `1`=失敗） |
| `Esc` | システムメニュー切替（一時停止/再開と連動） |
| `F1` | デバッグ HUD の表示切替 |

---

## ドキュメント

（詳細ガイドは現在英語・中国語で記述されています）

- [docs/GETTING_STARTED.md](docs/GETTING_STARTED.md) — 環境構築・ビルド・テスト・パッケージ・トラブルシューティング
- [docs/GAME_DEV.md](docs/GAME_DEV.md) — サブシステム API リファレンスとコード例
- [docs/HOTUPDATE_GUIDE.md](docs/HOTUPDATE_GUIDE.md) — リモートマニフェスト更新・HMAC-SHA1・`ChunkDownloader`
- [docs/UBA_GUIDE.md](docs/UBA_GUIDE.md) — GoWind UBA SDK 設定と利用方法

---

## 動作要件

- **Unreal Engine 5.9**（デフォルトパス `D:\Programs\Epic Games\UE_5.9`、`-EngineRoot` / `--engine` で変更可）
- **Visual Studio 2022 / 2026**（MSVC C++ ゲーム開発ワークロード）
- **Python 3**（`tools/new_game.py`、`deploy.py`、`serve_hotupdate.py`、`player_smoke.py` で使用）
