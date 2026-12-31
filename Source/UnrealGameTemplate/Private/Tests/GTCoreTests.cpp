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
#include "Common/GTVersionUtils.h"
#include "Core/GTEventBusSubsystem.h"
#include "Core/GTGameRegistry.h"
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

#endif // WITH_DEV_AUTOMATION_TESTS
