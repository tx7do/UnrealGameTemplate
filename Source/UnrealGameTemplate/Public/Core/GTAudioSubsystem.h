// Copyright UnrealGameTemplate. All Rights Reserved.
// 音频管理子系统：BGM/SFX 音量联动 UGTPlayerSettingsSubsystem，退出时自动释放组件。

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Common/GTPlayerSettingsSubsystem.h"
#include "GTAudioSubsystem.generated.h"

class USoundBase;
class UAudioComponent;

UCLASS()
class UNREALGAMETEMPLATE_API UGTAudioSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Audio")
	void PlayBGM(USoundBase* Sound, float FadeInDuration = 0.5f);

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Audio")
	void StopBGM(float FadeOutDuration = 0.5f);

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Audio")
	void PlaySFX(USoundBase* Sound, float VolumeMultiplier = 1.0f);

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Audio")
	void RefreshVolumes();

private:
	UFUNCTION()
	void HandleSettingsChanged(const FGTPlayerSettingsData& NewSettings);

	UPROPERTY()
	TObjectPtr<UAudioComponent> BGMComponent;
};
