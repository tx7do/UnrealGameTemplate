// Copyright UnrealGameTemplate. All Rights Reserved.

#include "Core/GTObjectPoolSubsystem.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"

void UGTObjectPoolSubsystem::Deinitialize()
{
	ClearAll();
	Super::Deinitialize();
}

void UGTObjectPoolSubsystem::Prewarm(TSubclassOf<AActor> ActorClass, int32 Count)
{
	UWorld* World = GetWorld();
	if (!World || !ActorClass || Count <= 0)
	{
		return;
	}

	TArray<TWeakObjectPtr<AActor>>& Pool = Pools.FindOrAdd(ActorClass.Get());
	for (int32 i = 0; i < Count; ++i)
	{
		FActorSpawnParameters Params;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		if (AActor* Actor = World->SpawnActor<AActor>(ActorClass, FTransform::Identity, Params))
		{
			Actor->SetActorHiddenInGame(true);
			Actor->SetActorEnableCollision(false);
			Actor->SetActorTickEnabled(false);
			Pool.Add(Actor);
		}
	}
}

AActor* UGTObjectPoolSubsystem::Get(TSubclassOf<AActor> ActorClass, const FTransform& Transform)
{
	UWorld* World = GetWorld();
	if (!World || !ActorClass)
	{
		return nullptr;
	}

	if (TArray<TWeakObjectPtr<AActor>>* Pool = Pools.Find(ActorClass.Get()))
	{
		while (Pool->Num() > 0)
		{
			if (AActor* Actor = Pool->Pop().Get())
			{
				if (IsValid(Actor))
				{
					Actor->SetActorTransform(Transform, false, nullptr, ETeleportType::TeleportPhysics);
					Actor->SetActorHiddenInGame(false);
					Actor->SetActorEnableCollision(true);
					Actor->SetActorTickEnabled(true);
					return Actor;
				}
			}
		}
	}

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	return World->SpawnActor<AActor>(ActorClass, Transform, Params);
}

void UGTObjectPoolSubsystem::Release(AActor* Actor)
{
	if (!IsValid(Actor))
	{
		return;
	}
	Actor->SetActorHiddenInGame(true);
	Actor->SetActorEnableCollision(false);
	Actor->SetActorTickEnabled(false);
	Pools.FindOrAdd(Actor->GetClass()).Add(Actor);
}

void UGTObjectPoolSubsystem::ClearAll()
{
	for (TPair<TObjectPtr<UClass>, TArray<TWeakObjectPtr<AActor>>>& Pair : Pools)
	{
		for (const TWeakObjectPtr<AActor>& WeakActor : Pair.Value)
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
	Pools.Empty();
}
