// Copyright UnrealGameTemplate. All Rights Reserved.
// 游戏清单解析（Content/Games/games.json）：单条目 = 单游戏模式，多条目 = 多游戏大厅模式。

#pragma once

#include "CoreMinimal.h"
#include "GTGameRegistry.generated.h"

USTRUCT(BlueprintType)
struct UNREALGAMETEMPLATE_API FGTGameEntry
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GameRegistry")
	FString Id;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GameRegistry")
	FString Name;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GameRegistry")
	FString NameEn;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GameRegistry")
	FString Version = TEXT("1.0.0");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GameRegistry")
	FString EntryMap;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GameRegistry")
	FString Description;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GameRegistry")
	int32 ChunkId = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GameRegistry")
	bool bEnabled = true;
};

USTRUCT(BlueprintType)
struct UNREALGAMETEMPLATE_API FGTGameRegistry
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GameRegistry")
	int32 SchemaVersion = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GameRegistry")
	FString MinAppVersion;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GameRegistry")
	TArray<FGTGameEntry> Games;

	/** 从 JSON 字符串解析清单。 */
	static bool ParseFromJson(const FString& JsonString, FGTGameRegistry& OutRegistry, FString& OutError);

	/** 从 Content 相对路径加载（默认 Games/games.json）。 */
	static bool LoadFromContent(FGTGameRegistry& OutRegistry, FString& OutError, const FString& RelativePath = TEXT("Games/games.json"));

	/** 返回所有启用的游戏条目。 */
	TArray<FGTGameEntry> GetEnabledGames() const;

	/** 按 Id 查找游戏条目。 */
	const FGTGameEntry* FindById(const FString& GameId) const;

	/** 当前是否为单游戏模式（启用条目数 <= 1）。 */
	bool IsSingleGameMode() const { return GetEnabledGames().Num() <= 1; }
};
