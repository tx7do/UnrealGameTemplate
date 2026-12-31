// Copyright UnrealGameTemplate. All Rights Reserved.

#include "Common/GTPlayerSettingsSubsystem.h"
#include "Common/GTAtomicFile.h"
#include "Engine/Engine.h"
#include "JsonObjectConverter.h"
#include "Misc/Paths.h"

void UGTPlayerSettingsSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	Load();
	ApplyFrameRate();
}

FString UGTPlayerSettingsSubsystem::GetSettingsFilePath()
{
	return FPaths::Combine(FPaths::ProjectSavedDir(), TEXT("SaveGames"), TEXT("player_settings.json"));
}

void UGTPlayerSettingsSubsystem::SetMusicEnabled(bool bEnabled)
{
	if (Settings.bMusicEnabled != bEnabled)
	{
		Settings.bMusicEnabled = bEnabled;
		NotifyAndSave();
	}
}

void UGTPlayerSettingsSubsystem::SetSfxEnabled(bool bEnabled)
{
	if (Settings.bSfxEnabled != bEnabled)
	{
		Settings.bSfxEnabled = bEnabled;
		NotifyAndSave();
	}
}

void UGTPlayerSettingsSubsystem::SetVibrationEnabled(bool bEnabled)
{
	if (Settings.bVibrationEnabled != bEnabled)
	{
		Settings.bVibrationEnabled = bEnabled;
		NotifyAndSave();
	}
}

void UGTPlayerSettingsSubsystem::SetVolumes(float InMusicVolume, float InSfxVolume)
{
	Settings.MusicVolume = FMath::Clamp(InMusicVolume, 0.0f, 1.0f);
	Settings.SfxVolume = FMath::Clamp(InSfxVolume, 0.0f, 1.0f);
	NotifyAndSave();
}

void UGTPlayerSettingsSubsystem::SetTargetFrameRate(int32 FPS)
{
	const int32 Clamped = FMath::Clamp(FPS, 30, 240);
	if (Settings.TargetFrameRate != Clamped)
	{
		Settings.TargetFrameRate = Clamped;
		ApplyFrameRate();
		NotifyAndSave();
	}
}

void UGTPlayerSettingsSubsystem::SetLanguage(const FString& InLanguage)
{
	if (!InLanguage.IsEmpty() && Settings.Language != InLanguage)
	{
		Settings.Language = InLanguage;
		NotifyAndSave();
	}
}

void UGTPlayerSettingsSubsystem::ApplyFrameRate() const
{
	if (GEngine)
	{
		GEngine->SetMaxFPS(static_cast<float>(FMath::Clamp(Settings.TargetFrameRate, 30, 240)));
	}
}

bool UGTPlayerSettingsSubsystem::Save()
{
	FString JsonStr;
	if (!FJsonObjectConverter::UStructToJsonObjectString(Settings, JsonStr))
	{
		return false;
	}
	return FGTAtomicFile::WriteStringAtomic(GetSettingsFilePath(), JsonStr, true);
}

bool UGTPlayerSettingsSubsystem::Load()
{
	FString JsonStr;
	bool bRecovered = false;
	if (!FGTAtomicFile::ReadStringWithBackup(GetSettingsFilePath(), JsonStr, bRecovered))
	{
		Settings = FGTPlayerSettingsData();
		return false;
	}

	FGTPlayerSettingsData Loaded;
	if (!FJsonObjectConverter::JsonObjectStringToUStruct(JsonStr, &Loaded))
	{
		Settings = FGTPlayerSettingsData();
		return false;
	}

	Settings = Loaded;
	if (bRecovered)
	{
		Save();
	}
	return true;
}

void UGTPlayerSettingsSubsystem::ResetToDefaults()
{
	Settings = FGTPlayerSettingsData();
	ApplyFrameRate();
	NotifyAndSave();
}

void UGTPlayerSettingsSubsystem::NotifyAndSave()
{
	Save();
	OnSettingsChanged.Broadcast(Settings);
}
