// Copyright UnrealGameTemplate. All Rights Reserved.

#include "Core/GTGameInstance.h"
#include "Common/GTAnalyticsSubsystem.h"
#include "Common/GTLocalizationSubsystem.h"
#include "Common/GTPlayerSettingsSubsystem.h"
#include "Core/GTGameFlowSubsystem.h"
#include "Core/GTGamePauseSubsystem.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "UI/GTDebugHudWidget.h"
#include "UI/GTLoadingOverlayWidget.h"
#include "UI/GTSystemMenuWidget.h"
#include "UnrealGameTemplate.h"

void UGTGameInstance::Init()
{
	Super::Init();

	const TCHAR* CmdLine = FCommandLine::Get();
	bSmokeTestMode = FParse::Param(CmdLine, TEXT("smoke-test"));
	bDebugHudEnabled = FParse::Param(CmdLine, TEXT("debug-hud"));

	FString Error;
	if (FGTGameRegistry::LoadFromContent(Registry, Error))
	{
		UE_LOG(LogGameTemplate, Log, TEXT("[Bootstrap] Loaded games.json: %d games (singleMode=%d)"),
			Registry.Games.Num(), Registry.IsSingleGameMode() ? 1 : 0);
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

	if (bDebugHudEnabled && GEngine && GEngine->GameViewport)
	{
		ToggleDebugHud();
	}

	if (bSmokeTestMode)
	{
		RunSmokeTestCheck();
	}
}

void UGTGameInstance::Shutdown()
{
	if (GEngine && GEngine->GameViewport)
	{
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

void UGTGameInstance::RunSmokeTestCheck()
{
	const bool bOk = Registry.Games.Num() > 0;
	UE_LOG(LogGameTemplate, Log, TEXT("[SmokeTest] result=%s games=%d"), bOk ? TEXT("PASS") : TEXT("FAIL"), Registry.Games.Num());
	FPlatformMisc::RequestExitWithStatus(false, bOk ? 0 : 1);
}
