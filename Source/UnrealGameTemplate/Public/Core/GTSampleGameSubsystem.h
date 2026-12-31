// Copyright UnrealGameTemplate. All Rights Reserved.
// 最小可玩示例子系统（可随时删除）：演示存档、事件总线、UBA 埋点的组合用法。

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GTSampleGameSubsystem.generated.h"

USTRUCT(BlueprintType)
struct UNREALGAMETEMPLATE_API FGTSampleSaveData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SampleGame")
	int32 Score = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SampleGame")
	int32 LevelIndex = 1;
};

UCLASS()
class UNREALGAMETEMPLATE_API UGTSampleGameSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	static inline const FName EventScoreChanged = FName(TEXT("Sample.ScoreChanged"));
	static constexpr const TCHAR* SaveKey = TEXT("sample_game");

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	UFUNCTION(BlueprintPure, Category = "GameTemplate|Sample")
	int32 GetScore() const { return Data.Score; }

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Sample")
	void AddScore(int32 Delta = 1);

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Sample")
	void ResetProgress();

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Sample")
	void ReloadFromActiveSlot();

private:
	void Save();

	UPROPERTY()
	FGTSampleSaveData Data;
};
