// Copyright UnrealGameTemplate. All Rights Reserved.

#include "Core/GTAudioSubsystem.h"
#include "Components/AudioComponent.h"
#include "Engine/GameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"

void UGTAudioSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	Collection.InitializeDependency<UGTPlayerSettingsSubsystem>();

	if (UGameInstance* GI = GetGameInstance())
	{
		if (UGTPlayerSettingsSubsystem* PlayerSettings = GI->GetSubsystem<UGTPlayerSettingsSubsystem>())
		{
			PlayerSettings->OnSettingsChanged.AddDynamic(this, &UGTAudioSubsystem::HandleSettingsChanged);
		}
	}
}

void UGTAudioSubsystem::Deinitialize()
{
	if (UGameInstance* GI = GetGameInstance())
	{
		if (UGTPlayerSettingsSubsystem* PlayerSettings = GI->GetSubsystem<UGTPlayerSettingsSubsystem>())
		{
			PlayerSettings->OnSettingsChanged.RemoveDynamic(this, &UGTAudioSubsystem::HandleSettingsChanged);
		}
	}
	if (BGMComponent)
	{
		BGMComponent->Stop();
		BGMComponent->DestroyComponent();
		BGMComponent = nullptr;
	}
	Super::Deinitialize();
}

void UGTAudioSubsystem::PlayBGM(USoundBase* Sound, float FadeInDuration)
{
	UWorld* World = GetWorld();
	if (!World || !Sound)
	{
		return;
	}

	if (!BGMComponent)
	{
		BGMComponent = UGameplayStatics::SpawnSound2D(World, Sound, 0.0f, 1.0f, 0.0f, nullptr, true, false);
	}
	else
	{
		BGMComponent->SetSound(Sound);
	}

	if (!BGMComponent)
	{
		return;
	}

	float TargetVol = 0.6f;
	if (UGameInstance* GI = GetGameInstance())
	{
		if (UGTPlayerSettingsSubsystem* PS = GI->GetSubsystem<UGTPlayerSettingsSubsystem>())
		{
			const FGTPlayerSettingsData Data = PS->GetSettings();
			TargetVol = Data.bMusicEnabled ? Data.MusicVolume : 0.0f;
		}
	}
	BGMComponent->FadeIn(FadeInDuration, TargetVol);
}

void UGTAudioSubsystem::StopBGM(float FadeOutDuration)
{
	if (BGMComponent && BGMComponent->IsPlaying())
	{
		BGMComponent->FadeOut(FadeOutDuration, 0.0f);
	}
}

void UGTAudioSubsystem::PlaySFX(USoundBase* Sound, float VolumeMultiplier)
{
	UWorld* World = GetWorld();
	if (!World || !Sound)
	{
		return;
	}

	float Vol = VolumeMultiplier;
	if (UGameInstance* GI = GetGameInstance())
	{
		if (UGTPlayerSettingsSubsystem* PS = GI->GetSubsystem<UGTPlayerSettingsSubsystem>())
		{
			const FGTPlayerSettingsData Data = PS->GetSettings();
			if (!Data.bSfxEnabled)
			{
				return;
			}
			Vol *= Data.SfxVolume;
		}
	}

	UGameplayStatics::PlaySound2D(World, Sound, Vol);
}

void UGTAudioSubsystem::RefreshVolumes()
{
	if (!BGMComponent)
	{
		return;
	}
	if (UGameInstance* GI = GetGameInstance())
	{
		if (UGTPlayerSettingsSubsystem* PS = GI->GetSubsystem<UGTPlayerSettingsSubsystem>())
		{
			const FGTPlayerSettingsData Data = PS->GetSettings();
			BGMComponent->SetVolumeMultiplier(Data.bMusicEnabled ? Data.MusicVolume : 0.0f);
		}
	}
}

void UGTAudioSubsystem::HandleSettingsChanged(const FGTPlayerSettingsData& NewSettings)
{
	if (BGMComponent)
	{
		BGMComponent->SetVolumeMultiplier(NewSettings.bMusicEnabled ? NewSettings.MusicVolume : 0.0f);
	}
}
