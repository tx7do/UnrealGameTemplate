// Copyright UnrealGameTemplate. All Rights Reserved.

#include "UI/GTSettingsPanelWidget.h"
#include "Common/GTLocalizationSubsystem.h"
#include "Common/GTPlayerSettingsSubsystem.h"
#include "Core/GTGameInstance.h"
#include "Core/GTSampleGameSubsystem.h"
#include "Core/GTSaveSubsystem.h"
#include "Styling/CoreStyle.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"

void SGTSettingsPanelWidget::Construct(const FArguments& InArgs)
{
	GameInstancePtr = InArgs._GameInstance;
	OnCloseDelegate = InArgs._OnClose;

	ChildSlot
	[
		SNew(SBox)
		.WidthOverride(340.0f)
		[
			SNew(SBorder)
			.BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
			.Padding(FMargin(20.0f))
			.BorderBackgroundColor(FLinearColor(0.08f, 0.09f, 0.13f, 0.96f))
			[
				SNew(SVerticalBox)
				+ SVerticalBox::Slot()
				.AutoHeight()
				.HAlign(HAlign_Center)
				.Padding(0.0f, 0.0f, 0.0f, 14.0f)
				[
					SNew(STextBlock)
					.Text_Lambda([this]() { return FText::FromString(Loc(TEXT("ui.settings.title"))); })
					.ColorAndOpacity(FLinearColor::White)
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(0.0f, 3.0f)
				[
					SNew(SButton)
					.OnClicked(this, &SGTSettingsPanelWidget::OnToggleMusic)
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
				+ SVerticalBox::Slot().AutoHeight().Padding(0.0f, 3.0f)
				[
					SNew(SButton)
					.OnClicked(this, &SGTSettingsPanelWidget::OnToggleSfx)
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
				+ SVerticalBox::Slot().AutoHeight().Padding(0.0f, 3.0f)
				[
					SNew(SButton)
					.OnClicked(this, &SGTSettingsPanelWidget::OnToggleVibration)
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
									bOn = PS->GetSettings().bVibrationEnabled;
								}
							}
							return FText::FromString(FString::Printf(TEXT("%s: %s"),
								*Loc(TEXT("ui.settings.vibration")),
								*Loc(bOn ? TEXT("ui.settings.on") : TEXT("ui.settings.off"))));
						})
					]
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(0.0f, 3.0f)
				[
					SNew(SButton)
					.OnClicked(this, &SGTSettingsPanelWidget::OnCycleFps)
					.HAlign(HAlign_Center)
					[
						SNew(STextBlock)
						.Text_Lambda([this]()
						{
							int32 Fps = 60;
							if (UGTGameInstance* GI = GameInstancePtr.Get())
							{
								if (UGTPlayerSettingsSubsystem* PS = GI->GetSubsystem<UGTPlayerSettingsSubsystem>())
								{
									Fps = PS->GetSettings().TargetFrameRate;
								}
							}
							return FText::FromString(FString::Printf(TEXT("%s: %d"), *Loc(TEXT("ui.settings.fps")), Fps));
						})
					]
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(0.0f, 3.0f)
				[
					SNew(SButton)
					.OnClicked(this, &SGTSettingsPanelWidget::OnToggleLanguage)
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
				+ SVerticalBox::Slot().AutoHeight().Padding(0.0f, 6.0f, 0.0f, 2.0f)
				[
					SNew(SButton)
					.OnClicked(this, &SGTSettingsPanelWidget::OnClearSlot)
					.HAlign(HAlign_Center)
					[
						SNew(STextBlock)
						.Text(FText::FromString(TEXT("Clear Active Slot")))
					]
				]
				+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0.0f, 2.0f)
				[
					SNew(STextBlock)
					.Text_Lambda([this]() { return FText::FromString(StatusNotice); })
					.ColorAndOpacity(FLinearColor(0.75f, 0.95f, 0.75f, 1.0f))
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(0.0f, 8.0f, 0.0f, 0.0f)
				[
					SNew(SButton)
					.OnClicked(this, &SGTSettingsPanelWidget::OnCloseClicked)
					.HAlign(HAlign_Center)
					[
						SNew(STextBlock)
						.Text_Lambda([this]() { return FText::FromString(Loc(TEXT("ui.common.close"))); })
					]
				]
			]
		]
	];
}

FString SGTSettingsPanelWidget::Loc(const FString& Key) const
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

FReply SGTSettingsPanelWidget::OnToggleMusic()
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

FReply SGTSettingsPanelWidget::OnToggleSfx()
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

FReply SGTSettingsPanelWidget::OnToggleVibration()
{
	if (UGTGameInstance* GI = GameInstancePtr.Get())
	{
		if (UGTPlayerSettingsSubsystem* PS = GI->GetSubsystem<UGTPlayerSettingsSubsystem>())
		{
			PS->SetVibrationEnabled(!PS->GetSettings().bVibrationEnabled);
		}
	}
	return FReply::Handled();
}

FReply SGTSettingsPanelWidget::OnCycleFps()
{
	if (UGTGameInstance* GI = GameInstancePtr.Get())
	{
		if (UGTPlayerSettingsSubsystem* PS = GI->GetSubsystem<UGTPlayerSettingsSubsystem>())
		{
			const int32 Cur = PS->GetSettings().TargetFrameRate;
			const int32 Next = (Cur < 60) ? 60 : (Cur < 120 ? 120 : 30);
			PS->SetTargetFrameRate(Next);
		}
	}
	return FReply::Handled();
}

FReply SGTSettingsPanelWidget::OnToggleLanguage()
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

FReply SGTSettingsPanelWidget::OnClearSlot()
{
	if (UGTGameInstance* GI = GameInstancePtr.Get())
	{
		if (UGTSaveSubsystem* Save = GI->GetSubsystem<UGTSaveSubsystem>())
		{
			const int32 ActiveSlot = Save->GetActiveSlot();
			Save->DeleteSlot(ActiveSlot);
			StatusNotice = FString::Printf(TEXT("Cleared Slot %d"), ActiveSlot);
		}
		if (UGTSampleGameSubsystem* Sample = GI->GetSubsystem<UGTSampleGameSubsystem>())
		{
			Sample->ReloadFromActiveSlot();
		}
	}
	return FReply::Handled();
}

FReply SGTSettingsPanelWidget::OnCloseClicked()
{
	OnCloseDelegate.ExecuteIfBound();
	return FReply::Handled();
}
