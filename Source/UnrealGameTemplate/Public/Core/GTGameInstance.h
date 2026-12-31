// Copyright UnrealGameTemplate. All Rights Reserved.
// 模板启动容器：加载 games.json 清单、初始化各子系统、支持 --smoke-test 与 --debug-hud 启动参数。

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "Core/GTGameRegistry.h"
#include "GTGameInstance.generated.h"

UCLASS()
class UNREALGAMETEMPLATE_API UGTGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	virtual void Init() override;
	virtual void OnStart() override;
	virtual void Shutdown() override;

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Bootstrap")
	void EnsureMainHud();

	UFUNCTION(BlueprintPure, Category = "GameTemplate|Bootstrap")
	const FGTGameRegistry& GetGameRegistry() const { return Registry; }

	UFUNCTION(BlueprintPure, Category = "GameTemplate|Bootstrap")
	bool IsSmokeTestMode() const { return bSmokeTestMode; }

	UFUNCTION(BlueprintPure, Category = "GameTemplate|Bootstrap")
	bool IsDebugHudEnabled() const { return bDebugHudEnabled; }

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Bootstrap")
	void ToggleSystemMenu();

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Bootstrap")
	void ToggleDebugHud();

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Bootstrap")
	void ShowLoadingOverlay(const FString& StatusText, float Progress = 0.0f);

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Bootstrap")
	void HideLoadingOverlay();

private:
	void RunSmokeTestCheck();

	FGTGameRegistry Registry;
	bool bSmokeTestMode = false;
	bool bDebugHudEnabled = false;

	TSharedPtr<class SGTMainHudWidget> MainHudWidget;
	TSharedPtr<class SGTSystemMenuWidget> SystemMenuWidget;
	TSharedPtr<class SGTDebugHudWidget> DebugHudWidget;
	TSharedPtr<class SGTLoadingOverlayWidget> LoadingOverlayWidget;
};
