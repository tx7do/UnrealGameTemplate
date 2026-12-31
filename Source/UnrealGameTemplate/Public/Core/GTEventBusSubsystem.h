// Copyright UnrealGameTemplate. All Rights Reserved.
// 轻量级解耦事件总线：支持 FName 事件名 + JSON/字符串载荷，快照遍历避免回调中增删失效。

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GTEventBusSubsystem.generated.h"

DECLARE_DELEGATE_TwoParams(FGTEventHandler, FName /*EventName*/, const FString& /*Payload*/);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnGTEventBroadcast, FName, EventName, const FString&, Payload);

UCLASS()
class UNREALGAMETEMPLATE_API UGTEventBusSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	/** C++ 订阅，返回句柄用于 Unsubscribe。 */
	FDelegateHandle Subscribe(FName EventName, const FGTEventHandler& Handler);

	/** C++ 退订。 */
	void Unsubscribe(FName EventName, FDelegateHandle Handle);

	/** 发布事件（同步、快照遍历安全）。 */
	UFUNCTION(BlueprintCallable, Category = "GameTemplate|EventBus")
	void Publish(FName EventName, const FString& Payload = TEXT(""));

	/** 清空所有订阅（游戏退出/返回大厅时由 GameFlow/GameScope 自动调用）。 */
	UFUNCTION(BlueprintCallable, Category = "GameTemplate|EventBus")
	void ClearAll();

	/** 蓝图全局监听入口。 */
	UPROPERTY(BlueprintAssignable, Category = "GameTemplate|EventBus")
	FOnGTEventBroadcast OnAnyEvent;

private:
	struct FSubscription
	{
		FDelegateHandle Handle;
		FGTEventHandler Handler;
	};

	TMap<FName, TArray<FSubscription>> Subscribers;
};
