// Copyright UnrealGameTemplate. All Rights Reserved.
// 游戏流程子系统：关卡切换、重开、返回大厅、当前游戏元数据与 UBA 埋点联动。

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Core/GTGameRegistry.h"
#include "GTGameFlowSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnGTLevelTransition, const FString&, MapPath);

UCLASS()
class UNREALGAMETEMPLATE_API UGTGameFlowSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintPure, Category = "GameTemplate|Flow")
	FString GetCurrentGameId() const { return CurrentGameId; }

	UFUNCTION(BlueprintPure, Category = "GameTemplate|Flow")
	FString GetCurrentGameVersion() const { return CurrentGameVersion; }

	UFUNCTION(BlueprintPure, Category = "GameTemplate|Flow")
	FString GetCurrentMap() const { return CurrentMap; }

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Flow")
	void EnterGame(const FGTGameEntry& Entry);

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Flow")
	void LoadLevel(const FString& MapPath);

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Flow")
	void RestartLevel();

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Flow")
	void ReturnToHall();

	UPROPERTY(BlueprintAssignable, Category = "GameTemplate|Flow")
	FOnGTLevelTransition OnLevelTransition;

private:
	void CleanupCurrentGameScope();

	FString CurrentGameId;
	FString CurrentGameVersion;
	FString CurrentMap;
};
