// Copyright UnrealGameTemplate. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"

class UGTGameInstance;

class UNREALGAMETEMPLATE_API SGTSystemMenuWidget : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SGTSystemMenuWidget) {}
		SLATE_ARGUMENT(TWeakObjectPtr<UGTGameInstance>, GameInstance)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

private:
	enum class EPage : uint8
	{
		Main,
		Settings,
		ConfirmReturn
	};

	FString Loc(const FString& Key) const;
	FText GetGameSubtitle() const;

	FReply OnResumeClicked();
	FReply OnOpenSettingsClicked();
	void OnCloseSettingsClicked();
	FReply OnReturnHallClicked();
	FReply OnConfirmReturnClicked();
	FReply OnCancelReturnClicked();

	TWeakObjectPtr<UGTGameInstance> GameInstancePtr;
	EPage CurrentPage = EPage::Main;
};
