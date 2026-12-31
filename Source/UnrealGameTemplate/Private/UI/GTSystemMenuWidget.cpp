// Copyright UnrealGameTemplate. All Rights Reserved.

#include "UI/GTSystemMenuWidget.h"
#include "Common/GTLocalizationSubsystem.h"
#include "Common/GTPlayerSettingsSubsystem.h"
#include "Core/GTGameFlowSubsystem.h"
#include "Core/GTGameInstance.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"

void SGTSystemMenuWidget::Construct(const FArguments& InArgs)
{
	GameInstancePtr = InArgs._GameInstance;

	ChildSlot
	[
		SNew(SBorder)
		.HAlign(HAlign_Center)
		.VAlign(VAlign_Center)
		.BorderBackgroundColor(FLinearColor(0.0f, 0.0f, 0.0f, 0.65f))
		[
			SNew(SBox)
			.WidthOverride(320.0f)
			[
				SNew(SBorder)
				.Padding(FMargin(20.0f))
				.BorderBackgroundColor(FLinearColor(0.08f, 0.09f, 0.12f, 0.96f))
				[
					SNew(SVerticalBox)
					+ SVerticalBox::Slot()
					.AutoHeight()
					.HAlign(HAlign_Center)
					.Padding(0.0f, 0.0f, 0.0f, 16.0f)
					[
						SNew(STextBlock)
						.Text_Lambda([this]() { return FText::FromString(Loc(TEXT("ui.menu.title"))); })
					]
					+ SVerticalBox::Slot()
					.AutoHeight()
					.Padding(0.0f, 4.0f)
					[
						SNew(SButton)
						.OnClicked(this, &SGTSystemMenuWidget::OnResumeClicked)
						.HAlign(HAlign_Center)
						[
							SNew(STextBlock)
							.Text_Lambda([this]() { return FText::FromString(Loc(TEXT("ui.menu.resume"))); })
						]
					]
					+ SVerticalBox::Slot()
					.AutoHeight()
					.Padding(0.0f, 4.0f)
					[
						SNew(SButton)
						.OnClicked(this, &SGTSystemMenuWidget::OnToggleMusicClicked)
						.HAlign(HAlign_Center)
						[
							SNew(STextBlock)
							.Text_Lambda([this]()
							{
								bool bOn = true;
								if (UGTGameInstance* GI = GameInstancePtr.Get())
								{
									if (UGTPlayerSettingsSubsystem* PS = GI->GetSubsystem<UGTPlayerSettingsSubsystem>())
									{
										bOn = PS->GetSettings().bMusicEnabled;
									}
								}
								return FText::FromString(FString::Printf(TEXT("%s: %s"),
									*Loc(TEXT("ui.settings.music")),
									*Loc(bOn ? TEXT("ui.settings.on") : TEXT("ui.settings.off"))));
							})
						]
					]
					+ SVerticalBox::Slot()
					.AutoHeight()
					.Padding(0.0f, 4.0f)
					[
						SNew(SButton)
						.OnClicked(this, &SGTSystemMenuWidget::OnToggleSfxClicked)
						.HAlign(HAlign_Center)
						[
							SNew(STextBlock)
							.Text_Lambda([this]()
							{
								bool bOn = true;
								if (UGTGameInstance* GI = GameInstancePtr.Get())
								{
									if (UGTPlayerSettingsSubsystem* PS = GI->GetSubsystem<UGTPlayerSettingsSubsystem>())
									{
										bOn = PS->GetSettings().bSfxEnabled;
									}
								}
								return FText::FromString(FString::Printf(TEXT("%s: %s"),
									*Loc(TEXT("ui.settings.sfx")),
									*Loc(bOn ? TEXT("ui.settings.on") : TEXT("ui.settings.off"))));
							})
						]
					]
					+ SVerticalBox::Slot()
					.AutoHeight()
					.Padding(0.0f, 4.0f)
					[
						SNew(SButton)
						.OnClicked(this, &SGTSystemMenuWidget::OnToggleLanguageClicked)
						.HAlign(HAlign_Center)
						[
							SNew(STextBlock)
							.Text_Lambda([this]()
							{
								FString Lang = TEXT("zh-CN");
								if (UGTGameInstance* GI = GameInstancePtr.Get())
								{
									if (UGTLocalizationSubsystem* L = GI->GetSubsystem<UGTLocalizationSubsystem>())
									{
										Lang = L->GetLanguage();
									}
								}
								return FText::FromString(FString::Printf(TEXT("%s: %s"), *Loc(TEXT("ui.settings.language")), *Lang));
							})
						]
					]
					+ SVerticalBox::Slot()
					.AutoHeight()
					.Padding(0.0f, 8.0f, 0.0f, 0.0f)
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

FReply SGTSystemMenuWidget::OnResumeClicked()
{
	if (UGTGameInstance* GI = GameInstancePtr.Get())
	{
		GI->ToggleSystemMenu();
	}
	return FReply::Handled();
}

FReply SGTSystemMenuWidget::OnToggleLanguageClicked()
{
	if (UGTGameInstance* GI = GameInstancePtr.Get())
	{
		if (UGTLocalizationSubsystem* L = GI->GetSubsystem<UGTLocalizationSubsystem>())
		{
			L->ToggleLanguage();
		}
	}
	return FReply::Handled();
}

FReply SGTSystemMenuWidget::OnToggleMusicClicked()
{
	if (UGTGameInstance* GI = GameInstancePtr.Get())
	{
		if (UGTPlayerSettingsSubsystem* PS = GI->GetSubsystem<UGTPlayerSettingsSubsystem>())
		{
			PS->SetMusicEnabled(!PS->GetSettings().bMusicEnabled);
		}
	}
	return FReply::Handled();
}

FReply SGTSystemMenuWidget::OnToggleSfxClicked()
{
	if (UGTGameInstance* GI = GameInstancePtr.Get())
	{
		if (UGTPlayerSettingsSubsystem* PS = GI->GetSubsystem<UGTPlayerSettingsSubsystem>())
		{
			PS->SetSfxEnabled(!PS->GetSettings().bSfxEnabled);
		}
	}
	return FReply::Handled();
}

FReply SGTSystemMenuWidget::OnReturnHallClicked()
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
