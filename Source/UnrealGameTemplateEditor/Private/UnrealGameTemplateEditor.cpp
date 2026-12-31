// Copyright UnrealGameTemplate. All Rights Reserved.

#include "UnrealGameTemplateEditor.h"
#include "Common/GTAnalyticsSubsystem.h"
#include "Core/GTGameRegistry.h"
#include "Core/GTSaveSubsystem.h"
#include "Core/GTUpdateManagerSubsystem.h"
#include "HAL/FileManager.h"
#include "HAL/PlatformProcess.h"
#include "Misc/MessageDialog.h"
#include "Misc/Paths.h"
#include "ToolMenus.h"
#include "UnrealGameTemplate.h"

#define LOCTEXT_NAMESPACE "FUnrealGameTemplateEditorModule"

void FUnrealGameTemplateEditorModule::StartupModule()
{
	UToolMenus::RegisterStartupCallback(FSimpleMulticastDelegate::FDelegate::CreateRaw(
		this, &FUnrealGameTemplateEditorModule::RegisterMenus));
}

void FUnrealGameTemplateEditorModule::ShutdownModule()
{
	UToolMenus::UnRegisterStartupCallback(this);
	UToolMenus::UnregisterOwner(this);
}

void FUnrealGameTemplateEditorModule::RegisterMenus()
{
	FToolMenuOwnerScoped OwnerScoped(this);

	UToolMenu* Menu = UToolMenus::Get()->ExtendMenu("LevelEditor.MainMenu");
	if (!Menu)
	{
		return;
	}

	UToolMenu* SubMenu = Menu->AddSubMenu(
		"MainMenu",
		NAME_None,
		"GameTemplateMenu",
		LOCTEXT("GameTemplateMenuLabel", "GameTemplate"),
		LOCTEXT("GameTemplateMenuTooltip", "UnrealGameTemplate diagnostics and utilities"));

	FToolMenuSection& Section = SubMenu->AddSection("GameTemplateTools", LOCTEXT("ToolsSection", "Tools"));
	Section.AddMenuEntry(
		"RunDiagnostics",
		LOCTEXT("RunDiagnosticsLabel", "运行模板诊断体检"),
		LOCTEXT("RunDiagnosticsTooltip", "检查 games.json、UBA 配置、热更地址与缓存状态"),
		FSlateIcon(),
		FUIAction(FExecuteAction::CreateRaw(this, &FUnrealGameTemplateEditorModule::RunDiagnostics)));

	Section.AddMenuEntry(
		"ClearHotUpdateCache",
		LOCTEXT("ClearCacheLabel", "清理热更缓存 (Saved/HotUpdate)"),
		LOCTEXT("ClearCacheTooltip", "删除本地缓存的 games.json 与热更文件"),
		FSlateIcon(),
		FUIAction(FExecuteAction::CreateRaw(this, &FUnrealGameTemplateEditorModule::ClearHotUpdateCache)));

	Section.AddMenuEntry(
		"ClearSaveDir",
		LOCTEXT("ClearSaveLabel", "清理默认存档目录 (Saved/SaveGames)"),
		LOCTEXT("ClearSaveTooltip", "清空本地存档目录"),
		FSlateIcon(),
		FUIAction(FExecuteAction::CreateRaw(this, &FUnrealGameTemplateEditorModule::ClearSaveDirectory)));

	Section.AddMenuEntry(
		"OpenSavedDir",
		LOCTEXT("OpenSavedLabel", "打开 Saved 目录"),
		LOCTEXT("OpenSavedTooltip", "在文件管理器中打开 Saved/"),
		FSlateIcon(),
		FUIAction(FExecuteAction::CreateRaw(this, &FUnrealGameTemplateEditorModule::OpenSavedDirectory)));
}

void FUnrealGameTemplateEditorModule::RunDiagnostics()
{
	TArray<FString> Lines;

	FGTGameRegistry Reg;
	FString Err;
	if (FGTGameRegistry::LoadFromContent(Reg, Err))
	{
		Lines.Add(FString::Printf(TEXT("[OK] games.json: %d games (mode=%s, minApp=%s)"),
			Reg.Games.Num(),
			Reg.IsSingleGameMode() ? TEXT("single") : TEXT("matrix"),
			Reg.MinAppVersion.IsEmpty() ? TEXT("-") : *Reg.MinAppVersion));
	}
	else
	{
		Lines.Add(FString::Printf(TEXT("[ERR] games.json: %s"), *Err));
	}

	if (const UGTUbaSettings* Uba = GetDefault<UGTUbaSettings>())
	{
		Lines.Add(FString::Printf(TEXT("[%s] UBA: enabled=%d configured=%d endpoint=%s"),
			Uba->IsConfigured() ? TEXT("OK") : TEXT("INFO"),
			Uba->bEnabled ? 1 : 0,
			Uba->IsConfigured() ? 1 : 0,
			*Uba->Endpoint));
	}

	if (const UGTHotUpdateSettings* HU = GetDefault<UGTHotUpdateSettings>())
	{
		Lines.Add(FString::Printf(TEXT("[OK] HotUpdate: env=%s manifest=%s sig=%s"),
			*HU->Environment,
			*HU->ManifestPath,
			HU->SignatureSecret.IsEmpty() ? TEXT("disabled") : TEXT("enabled")));
	}

	const bool bHasCache = IFileManager::Get().FileExists(*UGTUpdateManagerSubsystem::GetCachedManifestPath());
	Lines.Add(FString::Printf(TEXT("[INFO] Cached manifest exists: %s"), bHasCache ? TEXT("yes") : TEXT("no")));

	const FString Report = FString::Join(Lines, TEXT("\n"));
	UE_LOG(LogGameTemplate, Log, TEXT("[Diagnostics]\n%s"), *Report);
	FMessageDialog::Open(EAppMsgType::Ok, FText::FromString(Report));
}

void FUnrealGameTemplateEditorModule::ClearHotUpdateCache()
{
	const bool bOk = IFileManager::Get().DeleteDirectory(*UGTUpdateManagerSubsystem::GetCacheDir(), false, true);
	FMessageDialog::Open(EAppMsgType::Ok, FText::FromString(bOk
		? TEXT("已清理 Saved/HotUpdate 缓存目录。")
		: TEXT("清理 Saved/HotUpdate 失败或目录不存在。")));
}

void FUnrealGameTemplateEditorModule::ClearSaveDirectory()
{
	const FString Dir = UGTSaveSubsystem::GetSlotDir(0);
	const bool bOk = IFileManager::Get().DeleteDirectory(*Dir, false, true);
	FMessageDialog::Open(EAppMsgType::Ok, FText::FromString(bOk
		? TEXT("已清理 Saved/SaveGames 目录。")
		: TEXT("清理 Saved/SaveGames 失败或目录不存在。")));
}

void FUnrealGameTemplateEditorModule::OpenSavedDirectory()
{
	const FString Dir = FPaths::ConvertRelativePathToFull(FPaths::ProjectSavedDir());
	FPlatformProcess::ExploreFolder(*Dir);
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FUnrealGameTemplateEditorModule, UnrealGameTemplateEditor);
