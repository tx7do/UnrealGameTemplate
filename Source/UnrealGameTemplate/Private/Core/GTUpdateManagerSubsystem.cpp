// Copyright UnrealGameTemplate. All Rights Reserved.

#include "Core/GTUpdateManagerSubsystem.h"
#include "Common/GTAtomicFile.h"
#include "Common/GTRegistrySignature.h"
#include "Common/GTVersionUtils.h"
#include "HAL/FileManager.h"
#include "HttpModule.h"
#include "Interfaces/IHttpRequest.h"
#include "Interfaces/IHttpResponse.h"
#include "Misc/ConfigCacheIni.h"
#include "Misc/Paths.h"
#include "UnrealGameTemplate.h"

void UGTUpdateManagerSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	if (const UGTHotUpdateSettings* Cfg = GetDefault<UGTHotUpdateSettings>())
	{
		ActiveEnvironment = Cfg->Environment.IsEmpty() ? TEXT("dev") : Cfg->Environment;
		SignatureSecret = Cfg->SignatureSecret;
	}
}

void UGTUpdateManagerSubsystem::SetEnvironment(const FString& NewEnv)
{
	const FString Norm = NewEnv.TrimStartAndEnd().ToLower();
	if (Norm == TEXT("dev") || Norm == TEXT("test") || Norm == TEXT("prod"))
	{
		ActiveEnvironment = Norm;
	}
}

FString UGTUpdateManagerSubsystem::GetActiveServerUrl() const
{
	const UGTHotUpdateSettings* Cfg = GetDefault<UGTHotUpdateSettings>();
	if (!Cfg)
	{
		return TEXT("http://127.0.0.1:8080");
	}
	if (ActiveEnvironment == TEXT("prod")) return Cfg->ProdServerUrl;
	if (ActiveEnvironment == TEXT("test")) return Cfg->TestServerUrl;
	return Cfg->DevServerUrl;
}

FString UGTUpdateManagerSubsystem::GetManifestUrl() const
{
	const UGTHotUpdateSettings* Cfg = GetDefault<UGTHotUpdateSettings>();
	const FString Path = (Cfg && !Cfg->ManifestPath.IsEmpty()) ? Cfg->ManifestPath : TEXT("Games/games.json");
	FString Base = GetActiveServerUrl();
	while (Base.EndsWith(TEXT("/")))
	{
		Base.LeftChopInline(1);
	}
	FString Rel = Path;
	while (Rel.StartsWith(TEXT("/")))
	{
		Rel.RightChopInline(1);
	}
	return Base + TEXT("/") + Rel;
}

FString UGTUpdateManagerSubsystem::GetCacheDir()
{
	return FPaths::Combine(FPaths::ProjectSavedDir(), TEXT("HotUpdate"));
}

FString UGTUpdateManagerSubsystem::GetCachedManifestPath()
{
	return FPaths::Combine(GetCacheDir(), TEXT("games.json"));
}

void UGTUpdateManagerSubsystem::FetchRemoteManifest()
{
	if (bRequestInFlight)
	{
		return;
	}
	bRequestInFlight = true;

	const FString Url = GetManifestUrl();
	UE_LOG(LogGameTemplate, Log, TEXT("[UpdateManager] Fetching manifest from %s"), *Url);

	const UGTHotUpdateSettings* Cfg = GetDefault<UGTHotUpdateSettings>();
	const float Timeout = (Cfg && Cfg->RequestTimeoutSeconds > 0.0f) ? Cfg->RequestTimeoutSeconds : 10.0f;

	TSharedRef<IHttpRequest, ESPMode::ThreadSafe> Request = FHttpModule::Get().CreateRequest();
	Request->SetURL(Url);
	Request->SetVerb(TEXT("GET"));
	Request->SetTimeout(Timeout);
	Request->OnProcessRequestComplete().BindWeakLambda(this,
		[this](FHttpRequestPtr, const FHttpResponsePtr& Response, bool bSucceeded)
		{
			bRequestInFlight = false;
			if (!bSucceeded || !Response.IsValid())
			{
				const FString Err = TEXT("Network error while fetching remote manifest.");
				UE_LOG(LogGameTemplate, Warning, TEXT("[UpdateManager] %s"), *Err);
				OnUpdateError.Broadcast(Err);
				return;
			}
			const int32 Code = Response->GetResponseCode();
			if (Code < 200 || Code >= 300)
			{
				const FString Err = FString::Printf(TEXT("HTTP %d while fetching remote manifest."), Code);
				UE_LOG(LogGameTemplate, Warning, TEXT("[UpdateManager] %s"), *Err);
				OnUpdateError.Broadcast(Err);
				return;
			}

			FString AppVer = TEXT("1.0.0");
			GConfig->GetString(TEXT("/Script/EngineSettings.GeneralProjectSettings"), TEXT("ProjectVersion"), AppVer, GGameIni);
			const FString SigHeader = Response->GetHeader(TEXT("X-Manifest-Signature"));

			FString ApplyErr;
			if (!ApplyManifestJson(Response->GetContentAsString(), SigHeader, AppVer, ApplyErr))
			{
				UE_LOG(LogGameTemplate, Warning, TEXT("[UpdateManager] %s"), *ApplyErr);
				OnUpdateError.Broadcast(ApplyErr);
			}
		});
	Request->ProcessRequest();
}

bool UGTUpdateManagerSubsystem::ApplyManifestJson(const FString& JsonString, const FString& SignatureHex, const FString& CurrentAppVersion, FString& OutError)
{
	if (!FGTRegistrySignature::Verify(JsonString, SignatureHex, SignatureSecret))
	{
		OutError = TEXT("Manifest signature verification failed.");
		return false;
	}

	FGTGameRegistry Parsed;
	if (!FGTGameRegistry::ParseFromJson(JsonString, Parsed, OutError))
	{
		return false;
	}

	if (!FGTVersionUtils::IsAtLeast(CurrentAppVersion, Parsed.MinAppVersion))
	{
		OutError = FString::Printf(TEXT("App version %s is older than required minAppVersion %s."),
			*CurrentAppVersion, *Parsed.MinAppVersion);
		return false;
	}

	if (!FGTAtomicFile::WriteStringAtomic(GetCachedManifestPath(), JsonString, true))
	{
		OutError = TEXT("Failed to persist validated manifest to hot-update cache.");
		return false;
	}

	OnManifestUpdated.Broadcast(Parsed);
	return true;
}

bool UGTUpdateManagerSubsystem::LoadCachedOrBundledManifest(FGTGameRegistry& OutRegistry, FString& OutSource, FString& OutError) const
{
	const FString CachedPath = GetCachedManifestPath();
	FString CachedJson;
	bool bRecovered = false;
	if (FGTAtomicFile::ReadStringWithBackup(CachedPath, CachedJson, bRecovered))
	{
		FString CacheErr;
		if (FGTGameRegistry::ParseFromJson(CachedJson, OutRegistry, CacheErr))
		{
			OutSource = bRecovered ? TEXT("cache_backup") : TEXT("cache");
			return true;
		}
		UE_LOG(LogGameTemplate, Warning, TEXT("[UpdateManager] Cached manifest invalid (%s), falling back to bundled."), *CacheErr);
	}

	OutSource = TEXT("bundled");
	return FGTGameRegistry::LoadFromContent(OutRegistry, OutError);
}

bool UGTUpdateManagerSubsystem::ClearHotUpdateCache()
{
	return IFileManager::Get().DeleteDirectory(*GetCacheDir(), false, true);
}
