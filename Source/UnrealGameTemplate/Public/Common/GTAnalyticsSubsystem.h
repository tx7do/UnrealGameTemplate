// Copyright UnrealGameTemplate. All Rights Reserved.
// GoWind UBA 埋点门面子系统：从 Config/DefaultGame.ini 读取配置并驱动插件层 UUbaSubsystem。
// 未启用或未配置 AppId/AppSecret/Endpoint 时自动降级为 no-op。

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GTAnalyticsSubsystem.generated.h"

UCLASS(Config = Game, DefaultConfig)
class UNREALGAMETEMPLATE_API UGTUbaSettings : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(Config, EditAnywhere, Category = "UBA")
	bool bEnabled = false;

	UPROPERTY(Config, EditAnywhere, Category = "UBA")
	FString Endpoint = TEXT("http://localhost:5700");

	UPROPERTY(Config, EditAnywhere, Category = "UBA")
	FString AppId;

	UPROPERTY(Config, EditAnywhere, Category = "UBA")
	FString AppSecret;

	UPROPERTY(Config, EditAnywhere, Category = "UBA")
	FString Channel = TEXT("dev");

	UPROPERTY(Config, EditAnywhere, Category = "UBA")
	bool bDebug = false;

	bool IsConfigured() const
	{
		return bEnabled
			&& !Endpoint.IsEmpty()
			&& !AppId.IsEmpty()
			&& !AppSecret.IsEmpty();
	}
};

UCLASS()
class UNREALGAMETEMPLATE_API UGTAnalyticsSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	UFUNCTION(BlueprintPure, Category = "GameTemplate|Analytics")
	bool IsEnabled() const { return bInitialized; }

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Analytics")
	void Track(const FString& EventName,
	           const TMap<FString, FString>& Properties,
	           const FString& EventCategory = TEXT(""),
	           int32 Score = 0,
	           int32 Level = 0);

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Analytics")
	void TrackRisk(const FString& EventName,
	               const FString& RiskType,
	               const FString& RiskLevel,
	               float RiskScore,
	               const FString& Description,
	               const TMap<FString, FString>& Evidence);

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Analytics")
	void Identify(int64 UserId);

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Analytics")
	void ResetUser();

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Analytics")
	void Flush();

private:
	bool bInitialized = false;
};
