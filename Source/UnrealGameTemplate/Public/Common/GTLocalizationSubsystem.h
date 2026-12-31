// Copyright UnrealGameTemplate. All Rights Reserved.
// 轻量级多语言子系统（内置 zh-CN / en 框架文案；兜底顺序：当前语言 → zh-CN → key 本身）。

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GTLocalizationSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnGTLanguageChanged, const FString&, NewLanguage);

UCLASS()
class UNREALGAMETEMPLATE_API UGTLocalizationSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	UFUNCTION(BlueprintPure, Category = "GameTemplate|Localization")
	FString GetLanguage() const { return CurrentLanguage; }

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Localization")
	void SetLanguage(const FString& LanguageCode);

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Localization")
	void ToggleLanguage();

	UFUNCTION(BlueprintPure, Category = "GameTemplate|Localization")
	FString Get(const FString& Key) const;

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Localization")
	void SetEntry(const FString& LanguageCode, const FString& Key, const FString& Value);

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Localization")
	void SetTable(const FString& LanguageCode, const TMap<FString, FString>& Entries);

	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Localization")
	void RegisterDefaultTables();

	UPROPERTY(BlueprintAssignable, Category = "GameTemplate|Localization")
	FOnGTLanguageChanged OnLanguageChanged;

private:
	static constexpr const TCHAR* FallbackLanguage = TEXT("zh-CN");

	FString CurrentLanguage = TEXT("zh-CN");
	TMap<FString, TMap<FString, FString>> Tables;
};
