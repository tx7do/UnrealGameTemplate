// Copyright UnrealGameTemplate. All Rights Reserved.

#include "UI/GTMainHudWidget.h"
#include "Common/GTLocalizationSubsystem.h"
#include "Core/GTGameFlowSubsystem.h"
#include "Core/GTGameInstance.h"
#include "Core/GTSampleGameSubsystem.h"
#include "Core/GTSaveSubsystem.h"
#include "Styling/CoreStyle.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SSpacer.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"

void SGTMainHudWidget::Construct(const FArguments& InArgs)
{
	GameInstancePtr = InArgs._GameInstance;
	SetVisibility(EVisibility::SelfHitTestInvisible);

	TSharedRef<SVerticalBox> GamesListBox = SNew(SVerticalBox);
	if (UGTGameInstance* GI = GameInstancePtr.Get())
	{
		for (const FGTGameEntry& Entry : GI->GetGameRegistry().GetEnabledGames())
		{
			const FString CapturedId = Entry.Id;
			const FString Label = FString::Printf(TEXT("%s (%s v%s)"),
				Entry.Name.IsEmpty() ? *Entry.Id : *Entry.Name,
				*Entry.Id,
				*Entry.Version);

			GamesListBox->AddSlot()
			.AutoHeight()
			.Padding(0.0f, 3.0f)
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot()
				.FillWidth(1.0f)
				.VAlign(VAlign_Center)
				[
					SNew(STextBlock)
					.Text(FText::FromString(Label))
					.ColorAndOpacity(FLinearColor(0.92f, 0.94f, 0.98f, 1.0f))
				]
				+ SHorizontalBox::Slot()
				.AutoWidth()
				.Padding(8.0f, 0.0f, 0.0f, 0.0f)
				[
					SNew(SButton)
					.OnClicked_Lambda([this, CapturedId]() { return OnEnterGameClicked(CapturedId); })
					[
						SNew(STextBlock)
						.Text_Lambda([this]() { return FText::FromString(Loc(TEXT("ui.hall.enter"))); })
					]
				]
			];
		}
	}

	ChildSlot
	[
		SNew(SVerticalBox)
		// 顶部工具条
		+ SVerticalBox::Slot()
		.AutoHeight()
		.Padding(16.0f, 12.0f)
		[
			SNew(SBorder)
			.BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
			.Padding(FMargin(14.0f, 8.0f))
			.BorderBackgroundColor(FLinearColor(0.06f, 0.08f, 0.12f, 0.85f))
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot()
				.AutoWidth()
				.VAlign(VAlign_Center)
				[
					SNew(STextBlock)
					.Text(FText::FromString(TEXT("UnrealGameTemplate (UE 5.9)")))
					.ColorAndOpacity(FLinearColor(1.0f, 1.0f, 1.0f, 1.0f))
				]
				+ SHorizontalBox::Slot()
				.AutoWidth()
				.VAlign(VAlign_Center)
				.Padding(12.0f, 0.0f, 0.0f, 0.0f)
				[
					SNew(STextBlock)
					.Text(this, &SGTMainHudWidget::GetModeBadgeText)
					.ColorAndOpacity(FLinearColor(0.55f, 0.85f, 1.0f, 1.0f))
				]
				+ SHorizontalBox::Slot()
				.FillWidth(1.0f)
				[
					SNew(SSpacer)
				]
				+ SHorizontalBox::Slot()
				.AutoWidth()
				.Padding(4.0f, 0.0f)
				[
					SNew(SButton)
					.OnClicked(this, &SGTMainHudWidget::OnCycleSlotClicked)
					[
						SNew(STextBlock)
						.Text(this, &SGTMainHudWidget::GetSlotText)
					]
				]
				+ SHorizontalBox::Slot()
				.AutoWidth()
				.Padding(4.0f, 0.0f)
				[
					SNew(SButton)
					.OnClicked(this, &SGTMainHudWidget::OnToggleLanguageClicked)
					[
						SNew(STextBlock)
						.Text(this, &SGTMainHudWidget::GetLanguageButtonText)
					]
				]
				+ SHorizontalBox::Slot()
				.AutoWidth()
				.Padding(4.0f, 0.0f)
				[
					SNew(SButton)
					.OnClicked(this, &SGTMainHudWidget::OnToggleDebugHudClicked)
					[
						SNew(STextBlock)
						.Text(FText::FromString(TEXT("HUD (F1)")))
					]
				]
				+ SHorizontalBox::Slot()
				.AutoWidth()
				.Padding(4.0f, 0.0f, 0.0f, 0.0f)
				[
					SNew(SButton)
					.OnClicked(this, &SGTMainHudWidget::OnOpenMenuClicked)
					[
						SNew(STextBlock)
						.Text_Lambda([this]() { return FText::FromString(FString::Printf(TEXT("%s (Esc)"), *Loc(TEXT("ui.menu.title")))); })
					]
				]
			]
		]
		// 中间占位，保持底部/左上区域不遮挡 3D 场景
		+ SVerticalBox::Slot()
		.FillHeight(1.0f)
		[
			SNew(SSpacer)
		]
		// 左下角：大厅清单 + 示例玩法卡片
		+ SVerticalBox::Slot()
		.AutoHeight()
		.HAlign(HAlign_Left)
		.Padding(16.0f, 16.0f)
		[
			SNew(SBox)
			.WidthOverride(380.0f)
			[
				SNew(SBorder)
				.BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
				.Padding(FMargin(16.0f))
				.BorderBackgroundColor(FLinearColor(0.06f, 0.08f, 0.12f, 0.85f))
				[
					SNew(SVerticalBox)
					+ SVerticalBox::Slot()
					.AutoHeight()
					.Padding(0.0f, 0.0f, 0.0f, 8.0f)
					[
						SNew(STextBlock)
						.Text_Lambda([this]() { return FText::FromString(Loc(TEXT("ui.hall.title"))); })
						.ColorAndOpacity(FLinearColor(1.0f, 0.9f, 0.55f, 1.0f))
					]
					+ SVerticalBox::Slot()
					.AutoHeight()
					.Padding(0.0f, 0.0f, 0.0f, 12.0f)
					[
						GamesListBox
					]
					+ SVerticalBox::Slot()
					.AutoHeight()
					.Padding(0.0f, 0.0f, 0.0f, 6.0f)
					[
						SNew(STextBlock)
						.Text(this, &SGTMainHudWidget::GetScoreText)
						.ColorAndOpacity(FLinearColor(0.7f, 1.0f, 0.78f, 1.0f))
					]
					+ SVerticalBox::Slot()
					.AutoHeight()
					[
						SNew(SHorizontalBox)
						+ SHorizontalBox::Slot()
						.AutoWidth()
						.Padding(0.0f, 0.0f, 8.0f, 0.0f)
						[
							SNew(SButton)
							.OnClicked(this, &SGTMainHudWidget::OnAddScoreClicked)
							[
								SNew(STextBlock)
								.Text(FText::FromString(TEXT("+1 Score")))
							]
						]
						+ SHorizontalBox::Slot()
						.AutoWidth()
						.Padding(0.0f, 0.0f, 8.0f, 0.0f)
						[
							SNew(SButton)
							.OnClicked(this, &SGTMainHudWidget::OnResetScoreClicked)
							[
								SNew(STextBlock)
								.Text(FText::FromString(TEXT("Reset")))
							]
						]
						+ SHorizontalBox::Slot()
						.AutoWidth()
						[
							SNew(SButton)
							.OnClicked_Lambda([this]()
							{
								if (UGTGameInstance* GI = GameInstancePtr.Get())
								{
									if (UGTGameFlowSubsystem* Flow = GI->GetSubsystem<UGTGameFlowSubsystem>())
									{
										Flow->RestartLevel();
									}
								}
								return FReply::Handled();
							})
							[
								SNew(STextBlock)
								.Text(FText::FromString(TEXT("Restart")))
							]
						]
					]
				]
			]
		]
	];
}

FString SGTMainHudWidget::Loc(const FString& Key) const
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

FText SGTMainHudWidget::GetScoreText() const
{
	int32 Score = 0;
	if (UGTGameInstance* GI = GameInstancePtr.Get())
	{
		if (UGTSampleGameSubsystem* Sample = GI->GetSubsystem<UGTSampleGameSubsystem>())
		{
			Score = Sample->GetScore();
		}
	}
	return FText::FromString(FString::Printf(TEXT("Sample Score: %d"), Score));
}

FText SGTMainHudWidget::GetSlotText() const
{
	int32 SlotIdx = 0;
	if (UGTGameInstance* GI = GameInstancePtr.Get())
	{
		if (UGTSaveSubsystem* Save = GI->GetSubsystem<UGTSaveSubsystem>())
		{
			SlotIdx = Save->GetActiveSlot();
		}
	}
	return FText::FromString(FString::Printf(TEXT("Slot %d"), SlotIdx));
}

FText SGTMainHudWidget::GetLanguageButtonText() const
{
	FString Lang = TEXT("zh-CN");
	if (UGTGameInstance* GI = GameInstancePtr.Get())
	{
		if (UGTLocalizationSubsystem* L = GI->GetSubsystem<UGTLocalizationSubsystem>())
		{
			Lang = L->GetLanguage();
		}
	}
	return FText::FromString(Lang);
}

FText SGTMainHudWidget::GetModeBadgeText() const
{
	if (UGTGameInstance* GI = GameInstancePtr.Get())
	{
		const bool bSingle = GI->GetGameRegistry().IsSingleGameMode();
		return FText::FromString(bSingle ? TEXT("[Single]") : TEXT("[Matrix]"));
	}
	return FText::GetEmpty();
}

FReply SGTMainHudWidget::OnAddScoreClicked()
{
	if (UGTGameInstance* GI = GameInstancePtr.Get())
	{
		if (UGTSampleGameSubsystem* Sample = GI->GetSubsystem<UGTSampleGameSubsystem>())
		{
			Sample->AddScore(1);
		}
	}
	return FReply::Handled();
}

FReply SGTMainHudWidget::OnResetScoreClicked()
{
	if (UGTGameInstance* GI = GameInstancePtr.Get())
	{
		if (UGTSampleGameSubsystem* Sample = GI->GetSubsystem<UGTSampleGameSubsystem>())
		{
			Sample->ResetProgress();
		}
	}
	return FReply::Handled();
}

FReply SGTMainHudWidget::OnCycleSlotClicked()
{
	if (UGTGameInstance* GI = GameInstancePtr.Get())
	{
		if (UGTSaveSubsystem* Save = GI->GetSubsystem<UGTSaveSubsystem>())
		{
			const int32 NextSlot = (Save->GetActiveSlot() + 1) % 3;
			Save->SwitchSlot(NextSlot);
		}
		if (UGTSampleGameSubsystem* Sample = GI->GetSubsystem<UGTSampleGameSubsystem>())
		{
			Sample->ReloadFromActiveSlot();
		}
	}
	return FReply::Handled();
}

FReply SGTMainHudWidget::OnToggleLanguageClicked()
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

FReply SGTMainHudWidget::OnOpenMenuClicked()
{
	if (UGTGameInstance* GI = GameInstancePtr.Get())
	{
		GI->ToggleSystemMenu();
	}
	return FReply::Handled();
}

FReply SGTMainHudWidget::OnToggleDebugHudClicked()
{
	if (UGTGameInstance* GI = GameInstancePtr.Get())
	{
		GI->ToggleDebugHud();
	}
	return FReply::Handled();
}

FReply SGTMainHudWidget::OnEnterGameClicked(FString GameId)
{
	if (UGTGameInstance* GI = GameInstancePtr.Get())
	{
		if (const FGTGameEntry* Entry = GI->GetGameRegistry().FindById(GameId))
		{
			if (UGTGameFlowSubsystem* Flow = GI->GetSubsystem<UGTGameFlowSubsystem>())
			{
				Flow->EnterGame(*Entry);
			}
		}
	}
	return FReply::Handled();
}
