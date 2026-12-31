// Copyright UnrealGameTemplate. All Rights Reserved.
// 模板核心单元测试（UE Automation Test Framework）。
// 命令行执行示例：
//   UnrealEditor-Cmd.exe UnrealGameTemplate.uproject -ExecCmds="Automation RunTests GameTemplate;Quit" -NullRHI -Unattended

#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"
#include "Common/GTAtomicFile.h"
#include "Common/GTCryptoUtils.h"
#include "Common/GTFormatUtil.h"
#include "Common/GTLocalizationSubsystem.h"
#include "Common/GTPlayerSettingsSubsystem.h"
#include "Common/GTRegistrySignature.h"
#include "Common/GTVersionUtils.h"
#include "Core/GTEventBusSubsystem.h"
#include "Core/GTGamePauseSubsystem.h"
#include "Core/GTGameRegistry.h"
#include "Core/GTGameScopeSubsystem.h"
#include "Core/GTSaveSubsystem.h"
#include "Core/GTUpdateManagerSubsystem.h"
#include "Engine/GameInstance.h"
#include "HAL/FileManager.h"
#include "Misc/Paths.h"

#if WITH_DEV_AUTOMATION_TESTS

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGTVersionUtilsTest, "GameTemplate.Common.VersionUtils",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FGTVersionUtilsTest::RunTest(const FString& Parameters)
{
	TestEqual(TEXT("Equal versions"), FGTVersionUtils::Compare(TEXT("1.2.3"), TEXT("1.2.3")), 0);
	TestTrue(TEXT("Minor compare"), FGTVersionUtils::Compare(TEXT("1.2.0"), TEXT("1.10.0")) < 0);
	TestTrue(TEXT("Prefix v"), FGTVersionUtils::Compare(TEXT("v2.0.0"), TEXT("1.9.9")) > 0);
	TestTrue(TEXT("PreRelease lower than release"), FGTVersionUtils::Compare(TEXT("1.0.0-alpha"), TEXT("1.0.0")) < 0);
	TestTrue(TEXT("IsAtLeast empty min"), FGTVersionUtils::IsAtLeast(TEXT("0.1.0"), TEXT("")));
	TestTrue(TEXT("IsAtLeast pass"), FGTVersionUtils::IsAtLeast(TEXT("1.5.0"), TEXT("1.2.0")));
	TestFalse(TEXT("IsAtLeast fail"), FGTVersionUtils::IsAtLeast(TEXT("1.1.9"), TEXT("1.2.0")));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGTFormatUtilTest, "GameTemplate.Common.FormatUtil",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FGTFormatUtilTest::RunTest(const FString& Parameters)
{
	TestEqual(TEXT("Bytes"), FGTFormatUtil::FormatBytes(512), TEXT("512 B"));
	TestEqual(TEXT("KB"), FGTFormatUtil::FormatBytes(2048), TEXT("2.0 KB"));
	TestEqual(TEXT("MB"), FGTFormatUtil::FormatBytes(1024 * 1024), TEXT("1.00 MB"));
	TestEqual(TEXT("Duration mm:ss"), FGTFormatUtil::FormatDuration(125), TEXT("02:05"));
	TestEqual(TEXT("Duration hh:mm:ss"), FGTFormatUtil::FormatDuration(3661), TEXT("01:01:01"));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGTCryptoUtilsTest, "GameTemplate.Common.CryptoUtils",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FGTCryptoUtilsTest::RunTest(const FString& Parameters)
{
	TestEqual(TEXT("MD5 hello"), FGTCryptoUtils::MD5String(TEXT("hello")), TEXT("5d41402abc4b2a76b9719d911017c592"));

	const FString Plain = TEXT("{\"score\":42,\"name\":\"测试玩家\"}");
	const FString Key = TEXT("secret-passphrase-123");
	const FString Cipher = FGTCryptoUtils::EncryptStringAES(Plain, Key);
	TestTrue(TEXT("Encrypted prefix"), FGTCryptoUtils::IsEncryptedPayload(Cipher));
	TestNotEqual(TEXT("Cipher differs"), Cipher, Plain);

	FString Decrypted;
	TestTrue(TEXT("Decrypt success"), FGTCryptoUtils::DecryptStringAES(Cipher, Key, Decrypted));
	TestEqual(TEXT("Roundtrip match"), Decrypted, Plain);

	FString WrongDecrypted;
	TestFalse(TEXT("Plain is not encrypted"), FGTCryptoUtils::DecryptStringAES(Plain, Key, WrongDecrypted));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGTAtomicFileTest, "GameTemplate.Common.AtomicFile",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FGTAtomicFileTest::RunTest(const FString& Parameters)
{
	const FString TestPath = FPaths::Combine(FPaths::ProjectSavedDir(), TEXT("AutomationTemp"), TEXT("atomic_test.json"));
	const FString BackupPath = FGTAtomicFile::GetBackupPath(TestPath);
	IFileManager& FM = IFileManager::Get();
	FM.Delete(*TestPath, false, true, true);
	FM.Delete(*BackupPath, false, true, true);

	TestTrue(TEXT("First write"), FGTAtomicFile::WriteStringAtomic(TestPath, TEXT("{\"v\":1}"), true));
	TestTrue(TEXT("Second write creates backup"), FGTAtomicFile::WriteStringAtomic(TestPath, TEXT("{\"v\":2}"), true));
	TestTrue(TEXT("Backup exists"), FM.FileExists(*BackupPath));

	FString Content;
	bool bRecovered = false;
	TestTrue(TEXT("Read primary"), FGTAtomicFile::ReadStringWithBackup(TestPath, Content, bRecovered));
	TestFalse(TEXT("Not recovered"), bRecovered);
	TestEqual(TEXT("Primary content"), Content, TEXT("{\"v\":2}"));

	FM.Delete(*TestPath, false, true, true);
	TestTrue(TEXT("Recover from backup"), FGTAtomicFile::ReadStringWithBackup(TestPath, Content, bRecovered));
	TestTrue(TEXT("Recovered flag true"), bRecovered);
	TestEqual(TEXT("Backup content"), Content, TEXT("{\"v\":1}"));

	FM.Delete(*TestPath, false, true, true);
	FM.Delete(*BackupPath, false, true, true);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGTGameRegistryTest, "GameTemplate.Core.GameRegistry",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FGTGameRegistryTest::RunTest(const FString& Parameters)
{
	const FString SingleJson = TEXT(R"({"schemaVersion":1,"minAppVersion":"1.0.0","games":[{"id":"main","name":"主游戏","version":"1.2.0","entryMap":"/Game/Maps/Main","enabled":true}]})");
	FGTGameRegistry Reg;
	FString Err;
	TestTrue(TEXT("Parse single game"), FGTGameRegistry::ParseFromJson(SingleJson, Reg, Err));
	TestTrue(TEXT("Single game mode"), Reg.IsSingleGameMode());
	TestNotNull(TEXT("Find main"), Reg.FindById(TEXT("main")));

	const FString DupJson = TEXT(R"({"games":[{"id":"a"},{"id":"a"}]})");
	TestFalse(TEXT("Reject duplicate id"), FGTGameRegistry::ParseFromJson(DupJson, Reg, Err));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGTEventBusTest, "GameTemplate.Core.EventBus",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FGTEventBusTest::RunTest(const FString& Parameters)
{
	UGameInstance* FakeGI = NewObject<UGameInstance>();
	UGTEventBusSubsystem* Bus = NewObject<UGTEventBusSubsystem>(FakeGI);
	int32 CallCount = 0;
	FDelegateHandle Handle;
	Handle = Bus->Subscribe(TEXT("Test.Ping"), FGTEventHandler::CreateLambda([&](FName, const FString& Payload)
	{
		CallCount++;
		TestEqual(TEXT("Payload"), Payload, TEXT("ok"));
		// 测试回调内退订不会崩溃
		Bus->Unsubscribe(TEXT("Test.Ping"), Handle);
	}));

	Bus->Publish(TEXT("Test.Ping"), TEXT("ok"));
	Bus->Publish(TEXT("Test.Ping"), TEXT("ok"));
	TestEqual(TEXT("Called once"), CallCount, 1);
	Bus->ClearAll();
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGTLocalizationTest, "GameTemplate.Common.Localization",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FGTLocalizationTest::RunTest(const FString& Parameters)
{
	UGameInstance* FakeGI = NewObject<UGameInstance>();
	UGTLocalizationSubsystem* Loc = NewObject<UGTLocalizationSubsystem>(FakeGI);
	Loc->RegisterDefaultTables();
	Loc->SetEntry(TEXT("zh-CN"), TEXT("only.zh"), TEXT("仅中文"));
	TestEqual(TEXT("Default zh-CN"), Loc->Get(TEXT("ui.menu.title")), TEXT("系统菜单"));

	Loc->SetLanguage(TEXT("en"));
	TestEqual(TEXT("English title"), Loc->Get(TEXT("ui.menu.title")), TEXT("System Menu"));
	TestEqual(TEXT("Fallback to zh-CN"), Loc->Get(TEXT("only.zh")), TEXT("仅中文"));
	TestEqual(TEXT("Fallback to key"), Loc->Get(TEXT("missing.key")), TEXT("missing.key"));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGTSaveSubsystemTest, "GameTemplate.Core.SaveSubsystem",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FGTSaveSubsystemTest::RunTest(const FString& Parameters)
{
	UGameInstance* FakeGI = NewObject<UGameInstance>();
	UGTSaveSubsystem* Save = NewObject<UGTSaveSubsystem>(FakeGI);
	const int32 TestSlotA = 97;
	const int32 TestSlotB = 98;
	Save->DeleteSlot(TestSlotA);
	Save->DeleteSlot(TestSlotB);

	// 多槽隔离
	TestTrue(TEXT("Save slot A"), Save->SaveStringToSlot(TestSlotA, TEXT("prog"), TEXT("{\"s\":10}")));
	TestTrue(TEXT("Save slot B"), Save->SaveStringToSlot(TestSlotB, TEXT("prog"), TEXT("{\"s\":99}")));
	FString OutA, OutB;
	TestTrue(TEXT("Load slot A"), Save->LoadStringFromSlot(TestSlotA, TEXT("prog"), OutA));
	TestTrue(TEXT("Load slot B"), Save->LoadStringFromSlot(TestSlotB, TEXT("prog"), OutB));
	TestEqual(TEXT("Slot A value"), OutA, TEXT("{\"s\":10}"));
	TestEqual(TEXT("Slot B value"), OutB, TEXT("{\"s\":99}"));
	TestTrue(TEXT("Slot A has data"), Save->SlotHasAny(TestSlotA));

	// AES 加密往返
	Save->SetEncryptionKey(TEXT("test-save-key"));
	TestTrue(TEXT("Encrypted save"), Save->SaveStringToSlot(TestSlotA, TEXT("secret"), TEXT("{\"gold\":777}")));
	FString Decrypted;
	TestTrue(TEXT("Encrypted load"), Save->LoadStringFromSlot(TestSlotA, TEXT("secret"), Decrypted));
	TestEqual(TEXT("Encrypted match"), Decrypted, TEXT("{\"gold\":777}"));
	Save->SetEncryptionKey(TEXT(""));

	// 版本化存档 + 逐级迁移 (v1 -> v2 -> v3)
	TestTrue(TEXT("Save v1"), Save->SaveVersioned(TEXT("ver"), TEXT("v1"), 1, TestSlotA));
	FString Migrated;
	const bool bMigrated = Save->LoadVersioned(TEXT("ver"), 3, Migrated,
		[](int32 FromVer, FString& InOut)
		{
			InOut += FString::Printf(TEXT("->v%d"), FromVer + 1);
			return true;
		}, TestSlotA);
	TestTrue(TEXT("Migrate success"), bMigrated);
	TestEqual(TEXT("Migrated chain"), Migrated, TEXT("v1->v2->v3"));

	Save->DeleteSlot(TestSlotA);
	Save->DeleteSlot(TestSlotB);
	TestFalse(TEXT("Slot A cleared"), Save->SlotHasAny(TestSlotA));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGTGameScopeTest, "GameTemplate.Core.GameScope",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FGTGameScopeTest::RunTest(const FString& Parameters)
{
	UGameInstance* FakeGI = NewObject<UGameInstance>();
	UGTGameScopeSubsystem* Scope = NewObject<UGTGameScopeSubsystem>(FakeGI);
	TArray<int32> Order;
	Scope->OnDispose([&]() { Order.Add(1); });
	Scope->OnDispose([&]() { Order.Add(2); });
	Scope->OnDispose([&]() { Order.Add(3); });
	Scope->DisposeAll();
	TestEqual(TEXT("LIFO count"), Order.Num(), 3);
	if (Order.Num() == 3)
	{
		TestEqual(TEXT("First disposed is 3"), Order[0], 3);
		TestEqual(TEXT("Second disposed is 2"), Order[1], 2);
		TestEqual(TEXT("Last disposed is 1"), Order[2], 1);
	}
	// 幂等
	Scope->DisposeAll();
	TestEqual(TEXT("Idempotent"), Order.Num(), 3);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGTGamePauseTest, "GameTemplate.Core.GamePause",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FGTGamePauseTest::RunTest(const FString& Parameters)
{
	UGameInstance* FakeGI = NewObject<UGameInstance>();
	UGTGamePauseSubsystem* Pause = NewObject<UGTGamePauseSubsystem>(FakeGI);
	TestFalse(TEXT("Initially unpaused"), Pause->IsPaused());
	Pause->Pause();
	TestTrue(TEXT("Paused"), Pause->IsPaused());
	Pause->Pause();
	TestTrue(TEXT("Idempotent pause"), Pause->IsPaused());
	Pause->Toggle();
	TestFalse(TEXT("Toggled off"), Pause->IsPaused());
	Pause->Toggle();
	TestTrue(TEXT("Toggled on"), Pause->IsPaused());
	Pause->Resume();
	TestFalse(TEXT("Resumed"), Pause->IsPaused());
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGTPlayerSettingsTest, "GameTemplate.Common.PlayerSettings",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FGTPlayerSettingsTest::RunTest(const FString& Parameters)
{
	UGameInstance* FakeGI = NewObject<UGameInstance>();
	UGTPlayerSettingsSubsystem* PS = NewObject<UGTPlayerSettingsSubsystem>(FakeGI);
	PS->SetTargetFrameRate(999);
	TestEqual(TEXT("FPS clamped high"), PS->GetSettings().TargetFrameRate, 240);
	PS->SetTargetFrameRate(5);
	TestEqual(TEXT("FPS clamped low"), PS->GetSettings().TargetFrameRate, 30);
	PS->SetVolumes(-1.0f, 5.0f);
	TestEqual(TEXT("Music vol clamped"), PS->GetSettings().MusicVolume, 0.0f);
	TestEqual(TEXT("SFX vol clamped"), PS->GetSettings().SfxVolume, 1.0f);
	PS->ResetToDefaults();
	TestEqual(TEXT("Default FPS"), PS->GetSettings().TargetFrameRate, 60);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGTRegistrySignatureTest, "GameTemplate.Common.RegistrySignature",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FGTRegistrySignatureTest::RunTest(const FString& Parameters)
{
	// RFC 2202 HMAC-SHA1 test vector: key="key", data="The quick brown fox jumps over the lazy dog"
	const FString Hmac = FGTRegistrySignature::ComputeHmacSha1Hex(
		TEXT("The quick brown fox jumps over the lazy dog"),
		TEXT("key"));
	TestEqual(TEXT("RFC 2202 HMAC-SHA1"), Hmac, TEXT("de7c9b85b8b78aa6bc8a7a36f70a90701c9db4d9"));
	TestTrue(TEXT("Verify valid"), FGTRegistrySignature::Verify(TEXT("{\"a\":1}"), FGTRegistrySignature::ComputeHmacSha1Hex(TEXT("{\"a\":1}"), TEXT("s")), TEXT("s")));
	TestFalse(TEXT("Reject tampered"), FGTRegistrySignature::Verify(TEXT("{\"a\":2}"), FGTRegistrySignature::ComputeHmacSha1Hex(TEXT("{\"a\":1}"), TEXT("s")), TEXT("s")));
	TestTrue(TEXT("Empty secret bypasses"), FGTRegistrySignature::Verify(TEXT("{\"a\":1}"), TEXT(""), TEXT("")));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGTUpdateManagerTest, "GameTemplate.Core.UpdateManager",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FGTUpdateManagerTest::RunTest(const FString& Parameters)
{
	UGameInstance* FakeGI = NewObject<UGameInstance>();
	UGTUpdateManagerSubsystem* Mgr = NewObject<UGTUpdateManagerSubsystem>(FakeGI);
	Mgr->ClearHotUpdateCache();

	Mgr->SetEnvironment(TEXT("prod"));
	TestEqual(TEXT("Env prod"), Mgr->GetEnvironment(), TEXT("prod"));
	Mgr->SetEnvironment(TEXT("invalid"));
	TestEqual(TEXT("Invalid env ignored"), Mgr->GetEnvironment(), TEXT("prod"));

	FString Err;
	const FString GoodJson = TEXT(R"({"schemaVersion":1,"minAppVersion":"1.0.0","games":[{"id":"main","name":"主游戏","version":"2.0.0","entryMap":"/Game/Main","enabled":true}]})");
	TestTrue(TEXT("Apply good manifest"), Mgr->ApplyManifestJson(GoodJson, TEXT(""), TEXT("1.0.0"), Err));

	const FString TooNewJson = TEXT(R"({"schemaVersion":1,"minAppVersion":"9.0.0","games":[{"id":"main","version":"9.0.0"}]})");
	TestFalse(TEXT("Reject minAppVersion gate"), Mgr->ApplyManifestJson(TooNewJson, TEXT(""), TEXT("1.0.0"), Err));

	FGTGameRegistry Loaded;
	FString Source;
	TestTrue(TEXT("Load cached manifest"), Mgr->LoadCachedOrBundledManifest(Loaded, Source, Err));
	TestEqual(TEXT("Loaded from cache"), Source, TEXT("cache"));
	TestEqual(TEXT("Cached version"), Loaded.FindById(TEXT("main"))->Version, TEXT("2.0.0"));

	Mgr->ClearHotUpdateCache();
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
