// Copyright UnrealGameTemplate. All Rights Reserved.
// 热更环境配置与清单更新管理子系统（对标 UnityGameTemplate 的 HotUpdateConfig + GameUpdateManager）。
// 负责：dev/test/prod 环境切换、HTTP 拉取远程 games.json、可选签名校验、版本门禁、原子落盘缓存与回退内置清单。

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Core/GTGameRegistry.h"
#include "GTUpdateManagerSubsystem.generated.h"

UCLASS(Config = Game, DefaultConfig)
class UNREALGAMETEMPLATE_API UGTHotUpdateSettings : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(Config, EditAnywhere, Category = "HotUpdate")
	FString Environment = TEXT("dev");

	UPROPERTY(Config, EditAnywhere, Category = "HotUpdate")
	FString DevServerUrl = TEXT("http://127.0.0.1:8080");

	UPROPERTY(Config, EditAnywhere, Category = "HotUpdate")
	FString TestServerUrl = TEXT("http://127.0.0.1:8080");

	UPROPERTY(Config, EditAnywhere, Category = "HotUpdate")
	FString ProdServerUrl = TEXT("https://cdn.example.com");

	UPROPERTY(Config, EditAnywhere, Category = "HotUpdate")
	FString ManifestPath = TEXT("Games/games.json");

	UPROPERTY(Config, EditAnywhere, Category = "HotUpdate")
	FString SignatureSecret;

	UPROPERTY(Config, EditAnywhere, Category = "HotUpdate")
	float RequestTimeoutSeconds = 10.0f;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnGTManifestUpdated, const FGTGameRegistry&, NewRegistry);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnGTUpdateError, const FString&, ErrorMessage);

UCLASS()
class UNREALGAMETEMPLATE_API UGTUpdateManagerSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	UFUNCTION(BlueprintPure, Category = "GameTemplate|Update")
	FString GetEnvironment() const { return ActiveEnvironment; }

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Update")
	void SetEnvironment(const FString& NewEnv);

	UFUNCTION(BlueprintPure, Category = "GameTemplate|Update")
	FString GetActiveServerUrl() const;

	UFUNCTION(BlueprintPure, Category = "GameTemplate|Update")
	FString GetManifestUrl() const;

	/** 发起 HTTP GET 拉取远程清单；校验成功后原子写入 Saved/HotUpdate/games.json。 */
	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Update")
	void FetchRemoteManifest();

	/** 校验并应用远程清单 JSON（可用于测试或自定义下载通道）。 */
	bool ApplyManifestJson(const FString& JsonString, const FString& SignatureHex, const FString& CurrentAppVersion, FString& OutError);

	/** 优先加载本地热更缓存清单，失败则回退到 Content/Games/games.json。 */
	bool LoadCachedOrBundledManifest(FGTGameRegistry& OutRegistry, FString& OutSource, FString& OutError) const;

	/** 清理 Saved/HotUpdate/ 缓存目录。 */
	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Update")
	bool ClearHotUpdateCache();

	static FString GetCacheDir();
	static FString GetCachedManifestPath();

	UPROPERTY(BlueprintAssignable, Category = "GameTemplate|Update")
	FOnGTManifestUpdated OnManifestUpdated;

	UPROPERTY(BlueprintAssignable, Category = "GameTemplate|Update")
	FOnGTUpdateError OnUpdateError;

private:
	FString ActiveEnvironment = TEXT("dev");
	FString SignatureSecret;
	bool bRequestInFlight = false;
};
