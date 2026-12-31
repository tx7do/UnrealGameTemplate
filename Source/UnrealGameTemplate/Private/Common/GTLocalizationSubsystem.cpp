// Copyright UnrealGameTemplate. All Rights Reserved.

#include "Common/GTLocalizationSubsystem.h"
#include "Common/GTPlayerSettingsSubsystem.h"
#include "Engine/GameInstance.h"

void UGTLocalizationSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	Collection.InitializeDependency<UGTPlayerSettingsSubsystem>();
	RegisterDefaultTables();

	if (UGameInstance* GI = GetGameInstance())
	{
		if (UGTPlayerSettingsSubsystem* PlayerSettings = GI->GetSubsystem<UGTPlayerSettingsSubsystem>())
		{
			const FString SavedLang = PlayerSettings->GetSettings().Language;
			if (!SavedLang.IsEmpty())
			{
				CurrentLanguage = SavedLang;
			}
		}
	}
}

void UGTLocalizationSubsystem::SetLanguage(const FString& LanguageCode)
{
	if (LanguageCode.IsEmpty() || CurrentLanguage == LanguageCode)
	{
		return;
	}
	CurrentLanguage = LanguageCode;

	if (UGameInstance* GI = GetGameInstance())
	{
		if (UGTPlayerSettingsSubsystem* PlayerSettings = GI->GetSubsystem<UGTPlayerSettingsSubsystem>())
		{
			PlayerSettings->SetLanguage(CurrentLanguage);
		}
	}

	OnLanguageChanged.Broadcast(CurrentLanguage);
}

void UGTLocalizationSubsystem::ToggleLanguage()
{
	SetLanguage(CurrentLanguage == TEXT("zh-CN") ? TEXT("en") : TEXT("zh-CN"));
}

FString UGTLocalizationSubsystem::Get(const FString& Key) const
{
	if (const TMap<FString, FString>* CurrentTable = Tables.Find(CurrentLanguage))
	{
		if (const FString* Found = CurrentTable->Find(Key))
		{
			return *Found;
		}
	}
	if (CurrentLanguage != FallbackLanguage)
	{
		if (const TMap<FString, FString>* FallbackTable = Tables.Find(FallbackLanguage))
		{
			if (const FString* Found = FallbackTable->Find(Key))
			{
				return *Found;
			}
		}
	}
	return Key;
}

void UGTLocalizationSubsystem::SetEntry(const FString& LanguageCode, const FString& Key, const FString& Value)
{
	Tables.FindOrAdd(LanguageCode).Add(Key, Value);
}

void UGTLocalizationSubsystem::SetTable(const FString& LanguageCode, const TMap<FString, FString>& Entries)
{
	TMap<FString, FString>& Dest = Tables.FindOrAdd(LanguageCode);
	for (const TPair<FString, FString>& Pair : Entries)
	{
		Dest.Add(Pair.Key, Pair.Value);
	}
}

void UGTLocalizationSubsystem::RegisterDefaultTables()
{
	TMap<FString, FString> Zh;
	Zh.Add(TEXT("ui.menu.title"), TEXT("系统菜单"));
	Zh.Add(TEXT("ui.menu.resume"), TEXT("继续游戏"));
	Zh.Add(TEXT("ui.menu.settings"), TEXT("设置"));
	Zh.Add(TEXT("ui.menu.return_hall"), TEXT("返回大厅"));
	Zh.Add(TEXT("ui.menu.confirm_return"), TEXT("确认返回大厅？当前未保存进度可能丢失。"));
	Zh.Add(TEXT("ui.common.confirm"), TEXT("确认"));
	Zh.Add(TEXT("ui.common.cancel"), TEXT("取消"));
	Zh.Add(TEXT("ui.common.close"), TEXT("关闭"));
	Zh.Add(TEXT("ui.settings.title"), TEXT("设置"));
	Zh.Add(TEXT("ui.settings.music"), TEXT("音乐"));
	Zh.Add(TEXT("ui.settings.sfx"), TEXT("音效"));
	Zh.Add(TEXT("ui.settings.vibration"), TEXT("震动"));
	Zh.Add(TEXT("ui.settings.fps"), TEXT("帧率上限"));
	Zh.Add(TEXT("ui.settings.language"), TEXT("语言"));
	Zh.Add(TEXT("ui.settings.on"), TEXT("开"));
	Zh.Add(TEXT("ui.settings.off"), TEXT("关"));
	Zh.Add(TEXT("ui.loading.default"), TEXT("加载中…"));
	Zh.Add(TEXT("ui.hall.title"), TEXT("游戏大厅"));
	Zh.Add(TEXT("ui.hall.enter"), TEXT("进入"));

	TMap<FString, FString> En;
	En.Add(TEXT("ui.menu.title"), TEXT("System Menu"));
	En.Add(TEXT("ui.menu.resume"), TEXT("Resume"));
	En.Add(TEXT("ui.menu.settings"), TEXT("Settings"));
	En.Add(TEXT("ui.menu.return_hall"), TEXT("Return to Hall"));
	En.Add(TEXT("ui.menu.confirm_return"), TEXT("Return to Hall? Unsaved progress may be lost."));
	En.Add(TEXT("ui.common.confirm"), TEXT("Confirm"));
	En.Add(TEXT("ui.common.cancel"), TEXT("Cancel"));
	En.Add(TEXT("ui.common.close"), TEXT("Close"));
	En.Add(TEXT("ui.settings.title"), TEXT("Settings"));
	En.Add(TEXT("ui.settings.music"), TEXT("Music"));
	En.Add(TEXT("ui.settings.sfx"), TEXT("SFX"));
	En.Add(TEXT("ui.settings.vibration"), TEXT("Vibration"));
	En.Add(TEXT("ui.settings.fps"), TEXT("Target FPS"));
	En.Add(TEXT("ui.settings.language"), TEXT("Language"));
	En.Add(TEXT("ui.settings.on"), TEXT("ON"));
	En.Add(TEXT("ui.settings.off"), TEXT("OFF"));
	En.Add(TEXT("ui.loading.default"), TEXT("Loading..."));
	En.Add(TEXT("ui.hall.title"), TEXT("Game Hall"));
	En.Add(TEXT("ui.hall.enter"), TEXT("Enter"));

	SetTable(TEXT("zh-CN"), Zh);
	SetTable(TEXT("en"), En);
}
