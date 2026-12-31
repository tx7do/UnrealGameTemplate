// Copyright UnrealGameTemplate. All Rights Reserved.
// Actor 对象池子系统：按 UClass 分池复用，避免频繁 Spawn/Destroy。

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "GTObjectPoolSubsystem.generated.h"

UCLASS()
class UNREALGAMETEMPLATE_API UGTObjectPoolSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void Deinitialize() override;

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|ObjectPool")
	void Prewarm(TSubclassOf<AActor> ActorClass, int32 Count);

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|ObjectPool")
	AActor* Get(TSubclassOf<AActor> ActorClass, const FTransform& Transform);

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|ObjectPool")
	void Release(AActor* Actor);

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|ObjectPool")
	void ClearAll();

private:
	TMap<TObjectPtr<UClass>, TArray<TWeakObjectPtr<AActor>>> Pools;
};
