// Copyright UnrealGameTemplate. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"

class UNREALGAMETEMPLATE_API SGTLoadingOverlayWidget : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SGTLoadingOverlayWidget) {}
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

	void SetStatusText(const FString& InText);
	void SetProgress(float InProgress);

private:
	FString StatusText = TEXT("Loading...");
	float Progress = 0.0f;
};
