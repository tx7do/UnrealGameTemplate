// Copyright UnrealGameTemplate. All Rights Reserved.
// 退出清场作用域：登记游戏期间创建的 Actor 和清理回调，在 ReturnToHall / 退出时按 LIFO 顺序统一释放。

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GTGameScopeSubsystem.generated.h"

UCLASS()
class UNREALGAMETEMPLATE_API UGTGameScopeSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Deinitialize() override;

	/** 登记需要在游戏退出时销毁的 Actor。 */
	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Scope")
	void TrackActor(AActor* Actor);

	/** 登记清理回调（后登记的先执行）。 */
	void OnDispose(TFunction<void()> Callback);

	/** 执行全部清理回调并销毁所有已登记 Actor（幂等）。 */
	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Scope")
	void DisposeAll();

	UFUNCTION(BlueprintPure, Category = "GameTemplate|Scope")
	int32 GetTrackedActorCount() const { return TrackedActors.Num(); }

private:
	UPROPERTY()
	TArray<TWeakObjectPtr<AActor>> TrackedActors;

	TArray<TFunction<void()>> DisposeCallbacks;
};
