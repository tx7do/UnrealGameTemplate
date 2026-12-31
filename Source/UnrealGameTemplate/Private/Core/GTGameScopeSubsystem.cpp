// Copyright UnrealGameTemplate. All Rights Reserved.

#include "Core/GTGameScopeSubsystem.h"
#include "GameFramework/Actor.h"

void UGTGameScopeSubsystem::Deinitialize()
{
	DisposeAll();
	Super::Deinitialize();
}

void UGTGameScopeSubsystem::TrackActor(AActor* Actor)
{
	if (IsValid(Actor))
	{
		TrackedActors.AddUnique(Actor);
	}
}

void UGTGameScopeSubsystem::OnDispose(TFunction<void()> Callback)
{
	if (Callback)
	{
		DisposeCallbacks.Add(MoveTemp(Callback));
	}
}

void UGTGameScopeSubsystem::DisposeAll()
{
	// 1) 后登记的清理回调先执行
	TArray<TFunction<void()>> Callbacks = MoveTemp(DisposeCallbacks);
	DisposeCallbacks.Reset();
	for (int32 i = Callbacks.Num() - 1; i >= 0; --i)
	{
		if (Callbacks[i])
		{
			Callbacks[i]();
		}
	}

	// 2) 销毁登记的 Actor
	TArray<TWeakObjectPtr<AActor>> Actors = MoveTemp(TrackedActors);
	TrackedActors.Reset();
	for (const TWeakObjectPtr<AActor>& WeakActor : Actors)
	{
		if (AActor* Actor = WeakActor.Get())
		{
			if (IsValid(Actor))
			{
				Actor->Destroy();
			}
		}
	}
}
