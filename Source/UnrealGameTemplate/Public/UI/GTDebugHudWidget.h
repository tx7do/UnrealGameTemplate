// Copyright UnrealGameTemplate. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"

class UGTGameInstance;

class UNREALGAMETEMPLATE_API SGTDebugHudWidget : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SGTDebugHudWidget) {}
		SLATE_ARGUMENT(TWeakObjectPtr<UGTGameInstance>, GameInstance)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

private:
	FText GetHudText() const;
	TWeakObjectPtr<UGTGameInstance> GameInstancePtr;
};
