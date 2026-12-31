// Copyright UnrealGameTemplate. All Rights Reserved.

#include "UI/GTSystemMenuWidget.h"
#include "Common/GTLocalizationSubsystem.h"
#include "Core/GTGameFlowSubsystem.h"
#include "Core/GTGameInstance.h"
#include "Styling/CoreStyle.h"
#include "UI/GTSettingsPanelWidget.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SWidgetSwitcher.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"

void SGTSystemMenuWidget::Construct(const FArguments& InArgs)
{
	GameInstancePtr = InArgs._GameInstance;

	ChildSlot
	[
		SNew(SBorder)
		.BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
		.HAlign(HAlign_Center)
		.VAlign(VAlign_Center)
		.BorderBackgroundColor(FLinearColor(0.0f, 0.0f, 0.0f, 0.55f))
		[
			SNew(SWidgetSwitcher)
			.WidgetIndex_Lambda([this]() { return static_cast<int32>(CurrentPage); })

			// Page 0: 主系统菜单
			+ SWidgetSwitcher::Slot()
			[
				SNew(SBox)
				.WidthOverride(320.0f)
				[
					SNew(SBorder)
					.BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
					.Padding(FMargin(20.0f))
					.BorderBackgroundColor(FLinearColor(0.08f, 0.09f, 0.12f, 0.96f))
					[
						SNew(SVerticalBox)
						+ SVerticalBox::Slot()
						.AutoHeight()
						.HAlign(HAlign_Center)
						.Padding(0.0f, 0.0f, 0.0f, 4.0f)
						[
							SNew(STextBlock)
							.Text_Lambda([this]() { return FText::FromString(Loc(TEXT("ui.menu.title"))); })
							.ColorAndOpacity(FLinearColor::White)
						]
						+ SVerticalBox::Slot()
						.AutoHeight()
						.HAlign(HAlign_Center)
						.Padding(0.0f, 0.0f, 0.0f, 14.0f)
						[
							SNew(STextBlock)
							.Text(this, &SGTSystemMenuWidget::GetGameSubtitle)
							.ColorAndOpacity(FLinearColor(0.65f, 0.8f, 0.95f, 1.0f))
						]
						+ SVerticalBox::Slot().AutoHeight().Padding(0.0f, 4.0f)
						[
							SNew(SButton)
							.OnClicked(this, &SGTSystemMenuWidget::OnResumeClicked)
							.HAlign(HAlign_Center)
							[
								SNew(STextBlock)
								.Text_Lambda([this]() { return FText::FromString(Loc(TEXT("ui.menu.resume"))); })
							]
						]
						+ SVerticalBox::Slot().AutoHeight().Padding(0.0f, 4.0f)
						[
							SNew(SButton)
							.OnClicked(this, &SGTSystemMenuWidget::OnOpenSettingsClicked)
							.HAlign(HAlign_Center)
							[
								SNew(STextBlock)
								.Text_Lambda([this]() { return FText::FromString(Loc(TEXT("ui.menu.settings"))); })
							]
						]
						+ SVerticalBox::Slot().AutoHeight().Padding(0.0f, 8.0f, 0.0f, 0.0f)
						[
							SNew(SButton)
							.OnClicked(this, &SGTSystemMenuWidget::OnReturnHallClicked)
							.HAlign(HAlign_Center)
							[
								SNew(STextBlock)
								.Text_Lambda([this]() { return FText::FromString(Loc(TEXT("ui.menu.return_hall"))); })
							]
						]
					]
				]
			]

			// Page 1: 设置面板
			+ SWidgetSwitcher::Slot()
			[
				SNew(SGTSettingsPanelWidget)
				.GameInstance(GameInstancePtr)
				.OnClose(FSimpleDelegate::CreateSP(this, &SGTSystemMenuWidget::OnCloseSettingsClicked))
			]

			// Page 2: 返回大厅二次确认
			+ SWidgetSwitcher::Slot()
			[
				SNew(SBox)
				.WidthOverride(340.0f)
				[
					SNew(SBorder)
					.BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
					.Padding(FMargin(20.0f))
					.BorderBackgroundColor(FLinearColor(0.1f, 0.08f, 0.09f, 0.96f))
					[
						SNew(SVerticalBox)
						+ SVerticalBox::Slot()
						.AutoHeight()
						.HAlign(HAlign_Center)
						.Padding(0.0f, 0.0f, 0.0f, 16.0f)
						[
							SNew(STextBlock)
							.AutoWrapText(true)
							.Text_Lambda([this]() { return FText::FromString(Loc(TEXT("ui.menu.confirm_return"))); })
							.ColorAndOpacity(FLinearColor::White)
						]
						+ SVerticalBox::Slot().AutoHeight()
						[
							SNew(SHorizontalBox)
							+ SHorizontalBox::Slot().FillWidth(1.0f).Padding(0.0f, 0.0f, 6.0f, 0.0f)
							[
								SNew(SButton)
								.OnClicked(this, &SGTSystemMenuWidget::OnConfirmReturnClicked)
								.HAlign(HAlign_Center)
								[
									SNew(STextBlock)
									.Text_Lambda([this]() { return FText::FromString(Loc(TEXT("ui.common.confirm"))); })
								]
							]
							+ SHorizontalBox::Slot().FillWidth(1.0f).Padding(6.0f, 0.0f, 0.0f, 0.0f)
							[
								SNew(SButton)
								.OnClicked(this, &SGTSystemMenuWidget::OnCancelReturnClicked)
								.HAlign(HAlign_Center)
								[
									SNew(STextBlock)
									.Text_Lambda([this]() { return FText::FromString(Loc(TEXT("ui.common.cancel"))); })
								]
							]
						]
					]
				]
			]
		]
	];
}

FString SGTSystemMenuWidget::Loc(const FString& Key) const
{
	if (UGTGameInstance* GI = GameInstancePtr.Get())
	{
		if (UGTLocalizationSubsystem* L = GI->GetSubsystem<UGTLocalizationSubsystem>())
		{
			return L->Get(Key);
		}
	}
	return Key;
}

FText SGTSystemMenuWidget::GetGameSubtitle() const
{
	if (UGTGameInstance* GI = GameInstancePtr.Get())
	{
		if (UGTGameFlowSubsystem* Flow = GI->GetSubsystem<UGTGameFlowSubsystem>())
		{
			if (!Flow->GetCurrentGameId().IsEmpty())
			{
				return FText::FromString(FString::Printf(TEXT("%s v%s"),
					*Flow->GetCurrentGameId(),
					*Flow->GetCurrentGameVersion()));
			}
		}
	}
	return FText::FromString(TEXT("Lobby"));
}

FReply SGTSystemMenuWidget::OnResumeClicked()
{
	if (UGTGameInstance* GI = GameInstancePtr.Get())
	{
		GI->ToggleSystemMenu();
	}
	return FReply::Handled();
}

FReply SGTSystemMenuWidget::OnOpenSettingsClicked()
{
	CurrentPage = EPage::Settings;
	return FReply::Handled();
}

void SGTSystemMenuWidget::OnCloseSettingsClicked()
{
	CurrentPage = EPage::Main;
}

FReply SGTSystemMenuWidget::OnReturnHallClicked()
{
	CurrentPage = EPage::ConfirmReturn;
	return FReply::Handled();
}

FReply SGTSystemMenuWidget::OnConfirmReturnClicked()
{
	if (UGTGameInstance* GI = GameInstancePtr.Get())
	{
		if (UGTGameFlowSubsystem* Flow = GI->GetSubsystem<UGTGameFlowSubsystem>())
		{
			Flow->ReturnToHall();
		}
		GI->ToggleSystemMenu();
	}
	return FReply::Handled();
}

FReply SGTSystemMenuWidget::OnCancelReturnClicked()
{
	CurrentPage = EPage::Main;
	return FReply::Handled();
}
