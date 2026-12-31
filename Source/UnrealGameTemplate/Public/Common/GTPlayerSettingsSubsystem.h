// Copyright UnrealGameTemplate. All Rights Reserved.
// 全局玩家设置（音乐 / 音效 / 震动 / 帧率 / 语言），跨存档槽共享，独立原子落盘。

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GTPlayerSettingsSubsystem.generated.h"

USTRUCT(BlueprintType)
struct UNREALGAMETEMPLATE_API FGTPlayerSettingsData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
	bool bMusicEnabled = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
	bool bSfxEnabled = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
	bool bVibrationEnabled = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
	float MusicVolume = 0.6f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
	float SfxVolume = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
	int32 TargetFrameRate = 60;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
	FString Language = TEXT("zh-CN");
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnGTPlayerSettingsChanged, const FGTPlayerSettingsData&, NewSettings);

UCLASS()
class UNREALGAMETEMPLATE_API UGTPlayerSettingsSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	UFUNCTION(BlueprintPure, Category = "GameTemplate|Settings")
	FGTPlayerSettingsData GetSettings() const { return Settings; }

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Settings")
	void SetMusicEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Settings")
	void SetSfxEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Settings")
	void SetVibrationEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Settings")
	void SetVolumes(float InMusicVolume, float InSfxVolume);

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Settings")
	void SetTargetFrameRate(int32 FPS);

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Settings")
	void SetLanguage(const FString& InLanguage);

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Settings")
	void ApplyFrameRate() const;

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Settings")
	bool Save();

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Settings")
	bool Load();

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Settings")
	void ResetToDefaults();

	static FString GetSettingsFilePath();

	UPROPERTY(BlueprintAssignable, Category = "GameTemplate|Settings")
	FOnGTPlayerSettingsChanged OnSettingsChanged;

private:
	void NotifyAndSave();

	UPROPERTY()
	FGTPlayerSettingsData Settings;
};
