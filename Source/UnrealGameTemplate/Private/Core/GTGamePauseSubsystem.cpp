// Copyright UnrealGameTemplate. All Rights Reserved.

#include "Core/GTGamePauseSubsystem.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/CoreDelegates.h"

void UGTGamePauseSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	DeactivateHandle = FCoreDelegates::ApplicationWillDeactivateDelegate.AddUObject(
		this, &UGTGamePauseSubsystem::HandleApplicationWillDeactivate);
}

void UGTGamePauseSubsystem::Deinitialize()
{
	if (DeactivateHandle.IsValid())
	{
		FCoreDelegates::ApplicationWillDeactivateDelegate.Remove(DeactivateHandle);
		DeactivateHandle.Reset();
	}
	Super::Deinitialize();
}

void UGTGamePauseSubsystem::Pause()
{
	if (bPaused)
	{
		return;
	}
	bPaused = true;
	if (UWorld* World = GetWorld())
	{
		UGameplayStatics::SetGamePaused(World, true);
	}
	OnPauseChanged.Broadcast(true);
}

void UGTGamePauseSubsystem::Resume()
{
	if (!bPaused)
	{
		return;
	}
	bPaused = false;
	if (UWorld* World = GetWorld())
	{
		UGameplayStatics::SetGamePaused(World, false);
	}
	OnPauseChanged.Broadcast(false);
}

void UGTGamePauseSubsystem::Toggle()
{
	if (bPaused) Resume();
	else Pause();
}

void UGTGamePauseSubsystem::HandleApplicationWillDeactivate()
{
	if (bAutoPauseOnBackground)
	{
		// 切后台自动暂停，回前台不自动恢复，等待玩家通过系统菜单点「继续」
		Pause();
	}
}
