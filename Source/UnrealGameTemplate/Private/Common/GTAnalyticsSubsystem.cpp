// Copyright UnrealGameTemplate. All Rights Reserved.

#include "Common/GTAnalyticsSubsystem.h"
#include "UnrealGameTemplate.h"
#include "Engine/Engine.h"
#include "Misc/App.h"
#include "Misc/ConfigCacheIni.h"
#include "UbaSubsystem.h"

void UGTAnalyticsSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	const UGTUbaSettings* Cfg = GetDefault<UGTUbaSettings>();
	if (!Cfg || !Cfg->IsConfigured())
	{
		UE_LOG(LogGameTemplate, Log, TEXT("[UBA] disabled (Config/DefaultGame.ini [/Script/UnrealGameTemplate.GTUbaSettings] unconfigured)"));
		return;
	}

	if (!GEngine)
	{
		return;
	}

	UUbaSubsystem* Uba = GEngine->GetEngineSubsystem<UUbaSubsystem>();
	if (!Uba)
	{
		return;
	}

	FString ProjectVersion;
	GConfig->GetString(TEXT("/Script/EngineSettings.GeneralProjectSettings"), TEXT("ProjectVersion"), ProjectVersion, GGameIni);
	if (ProjectVersion.IsEmpty())
	{
		ProjectVersion = TEXT("1.0.0");
	}

	FUbaSettings Settings;
	Settings.AppId = Cfg->AppId;
	Settings.AppSecret = Cfg->AppSecret;
	Settings.Endpoint = Cfg->Endpoint;
	Settings.AppVersion = ProjectVersion;
	Settings.Channel = Cfg->Channel;
	Settings.Debug = Cfg->bDebug;

	Uba->Init(Settings);
	bInitialized = Uba->IsInitialized();
	UE_LOG(LogGameTemplate, Log, TEXT("[UBA] initialized: endpoint=%s appId=%s channel=%s"),
		*Cfg->Endpoint, *Cfg->AppId, *Cfg->Channel);
}

void UGTAnalyticsSubsystem::Deinitialize()
{
	if (bInitialized && GEngine)
	{
		if (UUbaSubsystem* Uba = GEngine->GetEngineSubsystem<UUbaSubsystem>())
		{
			Uba->Shutdown();
		}
	}
	bInitialized = false;
	Super::Deinitialize();
}

void UGTAnalyticsSubsystem::Track(const FString& EventName,
                                  const TMap<FString, FString>& Properties,
                                  const FString& EventCategory,
                                  int32 Score,
                                  int32 Level)
{
	if (!bInitialized || !GEngine) return;
	if (UUbaSubsystem* Uba = GEngine->GetEngineSubsystem<UUbaSubsystem>())
	{
		Uba->Track(EventName, Properties, EventCategory, TEXT(""), TEXT(""), Score, TEXT(""), TEXT(""), Level);
	}
}

void UGTAnalyticsSubsystem::TrackRisk(const FString& EventName,
                                      const FString& RiskType,
                                      const FString& RiskLevel,
                                      float RiskScore,
                                      const FString& Description,
                                      const TMap<FString, FString>& Evidence)
{
	if (!bInitialized || !GEngine) return;
	if (UUbaSubsystem* Uba = GEngine->GetEngineSubsystem<UUbaSubsystem>())
	{
		Uba->TrackRisk(EventName, RiskType, RiskLevel, RiskScore, Description, Evidence);
	}
}

void UGTAnalyticsSubsystem::Identify(int64 UserId)
{
	if (!bInitialized || !GEngine) return;
	if (UUbaSubsystem* Uba = GEngine->GetEngineSubsystem<UUbaSubsystem>())
	{
		Uba->Identify(UserId);
	}
}

void UGTAnalyticsSubsystem::ResetUser()
{
	if (!bInitialized || !GEngine) return;
	if (UUbaSubsystem* Uba = GEngine->GetEngineSubsystem<UUbaSubsystem>())
	{
		Uba->ResetUser();
	}
}

void UGTAnalyticsSubsystem::Flush()
{
	if (!bInitialized || !GEngine) return;
	if (UUbaSubsystem* Uba = GEngine->GetEngineSubsystem<UUbaSubsystem>())
	{
		Uba->Flush();
	}
}
