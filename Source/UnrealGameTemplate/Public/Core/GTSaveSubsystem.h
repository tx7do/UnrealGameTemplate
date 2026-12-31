// Copyright UnrealGameTemplate. All Rights Reserved.
// 多档存档子系统（槽位 0..99）：原子写入、.bak 备份恢复、版本迁移回调、可选 AES-256 加密。
// 目录约定：
//   Saved/SaveGames/{key}.json            ← 槽 0（默认槽）
//   Saved/SaveGames/slot_{N}/{key}.json   ← 槽 N

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GTSaveSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnGTSaveSlotChanged, int32, NewSlot);

using FGTSaveMigrationFunc = TFunction<bool(int32 /*FromVersion*/, FString& /*InOutJson*/)>;

UCLASS()
class UNREALGAMETEMPLATE_API UGTSaveSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	static constexpr int32 MinSlot = 0;
	static constexpr int32 MaxSlot = 99;

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	UFUNCTION(BlueprintPure, Category = "GameTemplate|Save")
	int32 GetActiveSlot() const { return ActiveSlot; }

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Save")
	void SwitchSlot(int32 SlotIndex);

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Save")
	void SetEncryptionKey(const FString& Passphrase);

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Save")
	bool SaveString(const FString& Key, const FString& JsonContent);

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Save")
	bool SaveStringToSlot(int32 SlotIndex, const FString& Key, const FString& JsonContent);

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Save")
	bool LoadString(const FString& Key, FString& OutJsonContent);

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Save")
	bool LoadStringFromSlot(int32 SlotIndex, const FString& Key, FString& OutJsonContent);

	/** 保存带版本号的 JSON 载荷（包裹 {"__version": N, "data": ...}）。 */
	bool SaveVersioned(const FString& Key, const FString& DataJson, int32 Version, int32 SlotIndex = -1);

	/** 读取带版本号的 JSON 载荷；旧版无包裹时视作 version 0；版本低于 TargetVersion 时调用 Migrate。 */
	bool LoadVersioned(const FString& Key, int32 TargetVersion, FString& OutDataJson, FGTSaveMigrationFunc Migrate = nullptr, int32 SlotIndex = -1);

	UFUNCTION(BlueprintPure, Category = "GameTemplate|Save")
	bool SlotHasAny(int32 SlotIndex) const;

	UFUNCTION(BlueprintPure, Category = "GameTemplate|Save")
	TArray<int32> ListSlots() const;

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Save")
	bool DeleteSlot(int32 SlotIndex);

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Save")
	bool DeleteKey(const FString& Key, int32 SlotIndex = -1);

	static FString GetSlotDir(int32 SlotIndex);
	static FString GetFilePath(int32 SlotIndex, const FString& Key);
	static FString GetActiveSlotMetaPath();

	UPROPERTY(BlueprintAssignable, Category = "GameTemplate|Save")
	FOnGTSaveSlotChanged OnSlotChanged;

private:
	int32 ResolveSlot(int32 SlotIndex) const { return SlotIndex >= 0 ? FMath::Clamp(SlotIndex, MinSlot, MaxSlot) : ActiveSlot; }

	int32 ActiveSlot = 0;
	FString EncryptionKey;
};
