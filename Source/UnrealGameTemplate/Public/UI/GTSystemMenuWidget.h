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
	FString Loc(const FString& Key) const;
	FReply OnResumeClicked();
	FReply OnToggleLanguageClicked();
	FReply OnToggleMusicClicked();
	FReply OnToggleSfxClicked();
	FReply OnReturnHallClicked();

	TWeakObjectPtr<UGTGameInstance> GameInstancePtr;
};
