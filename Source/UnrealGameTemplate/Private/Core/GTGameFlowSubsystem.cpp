// Copyright UnrealGameTemplate. All Rights Reserved.

#include "Core/GTGameFlowSubsystem.h"
#include "Common/GTAnalyticsSubsystem.h"
#include "Core/GTEventBusSubsystem.h"
#include "Core/GTGameInstance.h"
#include "Core/GTGamePauseSubsystem.h"
#include "Core/GTGameScopeSubsystem.h"
#include "Engine/GameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "UnrealGameTemplate.h"

void UGTGameFlowSubsystem::EnterGame(const FGTGameEntry& Entry)
{
	CurrentGameId = Entry.Id;
	CurrentGameVersion = Entry.Version;

	UE_LOG(LogGameTemplate, Log, TEXT("[GameFlow] EnterGame: id=%s version=%s map=%s"),
		*CurrentGameId, *CurrentGameVersion, *Entry.EntryMap);

	if (UGameInstance* GI = GetGameInstance())
	{
		if (UGTAnalyticsSubsystem* Analytics = GI->GetSubsystem<UGTAnalyticsSubsystem>())
		{
			TMap<FString, FString> Props;
			Props.Add(TEXT("game_id"), CurrentGameId);
			Props.Add(TEXT("game_version"), CurrentGameVersion);
			Analytics->Track(TEXT("game_enter"), Props, TEXT("flow"));
		}
	}

	if (!Entry.EntryMap.IsEmpty())
	{
		LoadLevel(Entry.EntryMap);
	}
}

void UGTGameFlowSubsystem::LoadLevel(const FString& MapPath)
{
	if (MapPath.IsEmpty())
	{
		return;
	}

	if (UGameInstance* GI = GetGameInstance())
	{
		if (UGTGamePauseSubsystem* Pause = GI->GetSubsystem<UGTGamePauseSubsystem>())
		{
			Pause->Resume();
		}
		if (UGTAnalyticsSubsystem* Analytics = GI->GetSubsystem<UGTAnalyticsSubsystem>())
		{
			TMap<FString, FString> Props;
			Props.Add(TEXT("map"), MapPath);
			Analytics->Track(TEXT("level_load"), Props, TEXT("flow"));
		}
	}

	CurrentMap = MapPath;
	OnLevelTransition.Broadcast(MapPath);

	if (UGTGameInstance* GI = Cast<UGTGameInstance>(GetGameInstance()))
	{
		GI->ShowLoadingOverlay(FString::Printf(TEXT("Loading %s..."), *MapPath), 0.5f);
	}

	if (UWorld* World = GetWorld())
	{
		UGameplayStatics::OpenLevel(World, FName(*MapPath));
	}

	if (UGTGameInstance* GI = Cast<UGTGameInstance>(GetGameInstance()))
	{
		GI->HideLoadingOverlay();
	}
}

void UGTGameFlowSubsystem::RestartLevel()
{
	if (!CurrentMap.IsEmpty())
	{
		LoadLevel(CurrentMap);
	}
	else if (UWorld* World = GetWorld())
	{
		LoadLevel(World->GetMapName());
	}
}

void UGTGameFlowSubsystem::ReturnToHall()
{
	UE_LOG(LogGameTemplate, Log, TEXT("[GameFlow] ReturnToHall: leaving game=%s"), *CurrentGameId);

	CleanupCurrentGameScope();
	CurrentGameId.Empty();
	CurrentGameVersion.Empty();

	if (UGameInstance* GI = GetGameInstance())
	{
		if (UGTAnalyticsSubsystem* Analytics = GI->GetSubsystem<UGTAnalyticsSubsystem>())
		{
			Analytics->Flush();
		}
	}
}

void UGTGameFlowSubsystem::CleanupCurrentGameScope()
{
	if (UGameInstance* GI = GetGameInstance())
	{
		if (UGTGamePauseSubsystem* Pause = GI->GetSubsystem<UGTGamePauseSubsystem>())
		{
			Pause->Resume();
		}
		if (UGTEventBusSubsystem* EventBus = GI->GetSubsystem<UGTEventBusSubsystem>())
		{
			EventBus->ClearAll();
		}
		if (UGTGameScopeSubsystem* Scope = GI->GetSubsystem<UGTGameScopeSubsystem>())
		{
			Scope->DisposeAll();
		}
	}
}
