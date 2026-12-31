// Copyright UnrealGameTemplate. All Rights Reserved.

#include "Core/GTGameInstance.h"
#include "Common/GTAnalyticsSubsystem.h"
#include "Common/GTLocalizationSubsystem.h"
#include "Common/GTPlayerSettingsSubsystem.h"
#include "Core/GTGameFlowSubsystem.h"
#include "Core/GTGamePauseSubsystem.h"
#include "Core/GTUpdateManagerSubsystem.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "UI/GTDebugHudWidget.h"
#include "UI/GTLoadingOverlayWidget.h"
#include "UI/GTMainHudWidget.h"
#include "UI/GTSystemMenuWidget.h"
#include "UnrealGameTemplate.h"

void UGTGameInstance::Init()
{
	Super::Init();

	const TCHAR* CmdLine = FCommandLine::Get();
	bSmokeTestMode = FParse::Param(CmdLine, TEXT("smoke-test"));
	bDebugHudEnabled = FParse::Param(CmdLine, TEXT("debug-hud"));

	FString Error;
	FString Source = TEXT("bundled");
	bool bLoaded = false;
	if (UGTUpdateManagerSubsystem* UpdateMgr = GetSubsystem<UGTUpdateManagerSubsystem>())
	{
		bLoaded = UpdateMgr->LoadCachedOrBundledManifest(Registry, Source, Error);
	}
	else
	{
		bLoaded = FGTGameRegistry::LoadFromContent(Registry, Error);
	}

	if (bLoaded)
	{
		UE_LOG(LogGameTemplate, Log, TEXT("[Bootstrap] Loaded games.json (%s): %d games (singleMode=%d)"),
			*Source, Registry.Games.Num(), Registry.IsSingleGameMode() ? 1 : 0);
	}
	else
	{
		UE_LOG(LogGameTemplate, Warning, TEXT("[Bootstrap] %s"), *Error);
	}

	if (UGTAnalyticsSubsystem* Analytics = GetSubsystem<UGTAnalyticsSubsystem>())
	{
		TMap<FString, FString> Props;
		Props.Add(TEXT("mode"), Registry.IsSingleGameMode() ? TEXT("single") : TEXT("matrix"));
		Analytics->Track(TEXT("app_boot"), Props, TEXT("lifecycle"));
	}

	if (bSmokeTestMode)
	{
		return;
	}
}

void UGTGameInstance::OnStart()
{
	Super::OnStart();

	if (bSmokeTestMode)
	{
		RunSmokeTestCheck();
		return;
	}

	EnsureMainHud();

	if (bDebugHudEnabled && GEngine && GEngine->GameViewport && !DebugHudWidget.IsValid())
	{
		ToggleDebugHud();
	}
}

void UGTGameInstance::EnsureMainHud()
{
	if (bSmokeTestMode || MainHudWidget.IsValid() || !GEngine || !GEngine->GameViewport)
	{
		return;
	}

	MainHudWidget = SNew(SGTMainHudWidget).GameInstance(this);
	GEngine->GameViewport->AddViewportWidgetContent(MainHudWidget.ToSharedRef(), 10);
}

void UGTGameInstance::Shutdown()
{
	if (GEngine && GEngine->GameViewport)
	{
		if (MainHudWidget.IsValid())
		{
			GEngine->GameViewport->RemoveViewportWidgetContent(MainHudWidget.ToSharedRef());
			MainHudWidget.Reset();
		}
		if (SystemMenuWidget.IsValid())
		{
			GEngine->GameViewport->RemoveViewportWidgetContent(SystemMenuWidget.ToSharedRef());
			SystemMenuWidget.Reset();
		}
		if (DebugHudWidget.IsValid())
		{
			GEngine->GameViewport->RemoveViewportWidgetContent(DebugHudWidget.ToSharedRef());
			DebugHudWidget.Reset();
		}
		if (LoadingOverlayWidget.IsValid())
		{
			GEngine->GameViewport->RemoveViewportWidgetContent(LoadingOverlayWidget.ToSharedRef());
			LoadingOverlayWidget.Reset();
		}
	}
	Super::Shutdown();
}

void UGTGameInstance::ToggleSystemMenu()
{
	if (!GEngine || !GEngine->GameViewport)
	{
		return;
	}

	if (SystemMenuWidget.IsValid())
	{
		GEngine->GameViewport->RemoveViewportWidgetContent(SystemMenuWidget.ToSharedRef());
		SystemMenuWidget.Reset();
		if (UGTGamePauseSubsystem* Pause = GetSubsystem<UGTGamePauseSubsystem>())
		{
			Pause->Resume();
		}
		return;
	}

	if (UGTGamePauseSubsystem* Pause = GetSubsystem<UGTGamePauseSubsystem>())
	{
		Pause->Pause();
	}

	SystemMenuWidget = SNew(SGTSystemMenuWidget).GameInstance(this);
	GEngine->GameViewport->AddViewportWidgetContent(SystemMenuWidget.ToSharedRef(), 100);
}

void UGTGameInstance::ToggleDebugHud()
{
	if (!GEngine || !GEngine->GameViewport)
	{
		return;
	}

	if (DebugHudWidget.IsValid())
	{
		GEngine->GameViewport->RemoveViewportWidgetContent(DebugHudWidget.ToSharedRef());
		DebugHudWidget.Reset();
		return;
	}

	DebugHudWidget = SNew(SGTDebugHudWidget).GameInstance(this);
	GEngine->GameViewport->AddViewportWidgetContent(DebugHudWidget.ToSharedRef(), 900);
}

void UGTGameInstance::ShowLoadingOverlay(const FString& StatusText, float Progress)
{
	if (!GEngine || !GEngine->GameViewport)
	{
		return;
	}
	if (!LoadingOverlayWidget.IsValid())
	{
		LoadingOverlayWidget = SNew(SGTLoadingOverlayWidget);
		GEngine->GameViewport->AddViewportWidgetContent(LoadingOverlayWidget.ToSharedRef(), 1000);
	}
	LoadingOverlayWidget->SetStatusText(StatusText);
	LoadingOverlayWidget->SetProgress(Progress);
}

void UGTGameInstance::HideLoadingOverlay()
{
	if (LoadingOverlayWidget.IsValid() && GEngine && GEngine->GameViewport)
	{
		GEngine->GameViewport->RemoveViewportWidgetContent(LoadingOverlayWidget.ToSharedRef());
	}
	LoadingOverlayWidget.Reset();
}

void UGTGameInstance::RunSmokeTestCheck()
{
	const bool bOk = Registry.Games.Num() > 0;
	UE_LOG(LogGameTemplate, Log, TEXT("[SmokeTest] result=%s games=%d"), bOk ? TEXT("PASS") : TEXT("FAIL"), Registry.Games.Num());
	FPlatformMisc::RequestExitWithStatus(false, bOk ? 0 : 1);
}
