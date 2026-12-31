// Copyright UnrealGameTemplate. All Rights Reserved.

#include "UI/GTLoadingOverlayWidget.h"
#include "Styling/CoreStyle.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Notifications/SProgressBar.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"

void SGTLoadingOverlayWidget::Construct(const FArguments& InArgs)
{
	ChildSlot
	[
		SNew(SBorder)
		.BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
		.HAlign(HAlign_Center)
		.VAlign(VAlign_Center)
		.BorderBackgroundColor(FLinearColor(0.02f, 0.02f, 0.04f, 0.88f))
		[
			SNew(SVerticalBox)
			+ SVerticalBox::Slot()
			.AutoHeight()
			.HAlign(HAlign_Center)
			.Padding(0.0f, 0.0f, 0.0f, 12.0f)
			[
				SNew(STextBlock)
				.Text_Lambda([this]() { return FText::FromString(StatusText); })
			]
			+ SVerticalBox::Slot()
			.AutoHeight()
			[
				SNew(SProgressBar)
				.Percent_Lambda([this]() { return FMath::Clamp(Progress, 0.0f, 1.0f); })
			]
		]
	];
}

void SGTLoadingOverlayWidget::SetStatusText(const FString& InText)
{
	StatusText = InText;
}

void SGTLoadingOverlayWidget::SetProgress(float InProgress)
{
	Progress = FMath::Clamp(InProgress, 0.0f, 1.0f);
}
