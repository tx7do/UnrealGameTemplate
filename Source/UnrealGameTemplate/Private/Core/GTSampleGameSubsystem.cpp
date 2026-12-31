// Copyright UnrealGameTemplate. All Rights Reserved.

#include "Core/GTSampleGameSubsystem.h"
#include "Common/GTAnalyticsSubsystem.h"
#include "Core/GTEventBusSubsystem.h"
#include "Core/GTSaveSubsystem.h"
#include "Engine/GameInstance.h"
#include "JsonObjectConverter.h"

void UGTSampleGameSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	Collection.InitializeDependency<UGTSaveSubsystem>();
	ReloadFromActiveSlot();
}

void UGTSampleGameSubsystem::AddScore(int32 Delta)
{
	Data.Score += Delta;
	Save();

	if (UGameInstance* GI = GetGameInstance())
	{
		if (UGTEventBusSubsystem* EventBus = GI->GetSubsystem<UGTEventBusSubsystem>())
		{
			EventBus->Publish(EventScoreChanged, FString::FromInt(Data.Score));
		}
		if (UGTAnalyticsSubsystem* Analytics = GI->GetSubsystem<UGTAnalyticsSubsystem>())
		{
			TMap<FString, FString> Props;
			Props.Add(TEXT("delta"), FString::FromInt(Delta));
			Analytics->Track(TEXT("sample_score"), Props, TEXT("gameplay"), Data.Score, Data.LevelIndex);
		}
	}
}

void UGTSampleGameSubsystem::ResetProgress()
{
	Data = FGTSampleSaveData();
	Save();
	if (UGameInstance* GI = GetGameInstance())
	{
		if (UGTEventBusSubsystem* EventBus = GI->GetSubsystem<UGTEventBusSubsystem>())
		{
			EventBus->Publish(EventScoreChanged, FString::FromInt(Data.Score));
		}
	}
}

void UGTSampleGameSubsystem::ReloadFromActiveSlot()
{
	Data = FGTSampleSaveData();
	if (UGameInstance* GI = GetGameInstance())
	{
		if (UGTSaveSubsystem* SaveSys = GI->GetSubsystem<UGTSaveSubsystem>())
		{
			FString JsonStr;
			if (SaveSys->LoadString(SaveKey, JsonStr))
			{
				FJsonObjectConverter::JsonObjectStringToUStruct(JsonStr, &Data);
			}
		}
	}
}

void UGTSampleGameSubsystem::Save()
{
	if (UGameInstance* GI = GetGameInstance())
	{
		if (UGTSaveSubsystem* SaveSys = GI->GetSubsystem<UGTSaveSubsystem>())
		{
			FString JsonStr;
			if (FJsonObjectConverter::UStructToJsonObjectString(Data, JsonStr))
			{
				SaveSys->SaveString(SaveKey, JsonStr);
			}
		}
	}
}
