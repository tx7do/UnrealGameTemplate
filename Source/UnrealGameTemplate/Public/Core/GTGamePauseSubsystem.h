// Copyright UnrealGameTemplate. All Rights Reserved.
// 暂停子系统：支持切后台自动暂停（回前台不自动恢复，由系统菜单等待玩家点击继续）。

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GTGamePauseSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnGTGamePauseChanged, bool, bIsPaused);

UCLASS()
class UNREALGAMETEMPLATE_API UGTGamePauseSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	UFUNCTION(BlueprintPure, Category = "GameTemplate|Pause")
	bool IsPaused() const { return bPaused; }

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Pause")
	void Pause();

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Pause")
	void Resume();

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Pause")
	void Toggle();

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Pause")
	void SetAutoPauseOnBackground(bool bEnable) { bAutoPauseOnBackground = bEnable; }

	UPROPERTY(BlueprintAssignable, Category = "GameTemplate|Pause")
	FOnGTGamePauseChanged OnPauseChanged;

private:
	void HandleApplicationWillDeactivate();

	bool bPaused = false;
	bool bAutoPauseOnBackground = true;
	FDelegateHandle DeactivateHandle;
};
