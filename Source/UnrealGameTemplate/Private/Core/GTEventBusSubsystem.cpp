// Copyright UnrealGameTemplate. All Rights Reserved.

#include "Core/GTEventBusSubsystem.h"

FDelegateHandle UGTEventBusSubsystem::Subscribe(FName EventName, const FGTEventHandler& Handler)
{
	if (!Handler.IsBound())
	{
		return FDelegateHandle();
	}

	FSubscription Sub;
	Sub.Handle = Handler.GetHandle();
	Sub.Handler = Handler;
	Subscribers.FindOrAdd(EventName).Add(Sub);
	return Sub.Handle;
}

void UGTEventBusSubsystem::Unsubscribe(FName EventName, FDelegateHandle Handle)
{
	if (TArray<FSubscription>* List = Subscribers.Find(EventName))
	{
		List->RemoveAll([Handle](const FSubscription& Sub)
		{
			return Sub.Handle == Handle;
		});
		if (List->Num() == 0)
		{
			Subscribers.Remove(EventName);
		}
	}
}

void UGTEventBusSubsystem::Publish(FName EventName, const FString& Payload)
{
	if (const TArray<FSubscription>* List = Subscribers.Find(EventName))
	{
		// 快照遍历，确保回调内增删订阅安全
		const TArray<FSubscription> Snapshot = *List;
		for (const FSubscription& Sub : Snapshot)
		{
			if (Sub.Handler.IsBound())
			{
				Sub.Handler.Execute(EventName, Payload);
			}
		}
	}

	OnAnyEvent.Broadcast(EventName, Payload);
}

void UGTEventBusSubsystem::ClearAll()
{
	Subscribers.Empty();
	OnAnyEvent.Clear();
}
