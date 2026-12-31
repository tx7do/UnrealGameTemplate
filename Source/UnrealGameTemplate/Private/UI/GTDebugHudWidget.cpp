// Copyright UnrealGameTemplate. All Rights Reserved.

#include "UI/GTDebugHudWidget.h"
#include "Common/GTFormatUtil.h"
#include "Core/GTGameFlowSubsystem.h"
#include "Core/GTGameInstance.h"
#include "HAL/PlatformMemory.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Text/STextBlock.h"

void SGTDebugHudWidget::Construct(const FArguments& InArgs)
{
	GameInstancePtr = InArgs._GameInstance;

	ChildSlot
	[
		SNew(SBorder)
		.Padding(FMargin(8.0f, 6.0f))
		.HAlign(HAlign_Left)
		.VAlign(VAlign_Top)
		.BorderBackgroundColor(FLinearColor(0.0f, 0.0f, 0.0f, 0.55f))
		[
			SNew(STextBlock)
			.Text(this, &SGTDebugHudWidget::GetHudText)
			.ColorAndOpacity(FLinearColor(0.85f, 1.0f, 0.85f, 1.0f))
		]
	];
}

FText SGTDebugHudWidget::GetHudText() const
{
	const FPlatformMemoryStats MemStats = FPlatformMemory::GetStats();
	const float Fps = FApp::GetDeltaTime() > 0.0 ? static_cast<float>(1.0 / FApp::GetDeltaTime()) : 0.0f;
	FString GameId = TEXT("none");
	FString GameVer = TEXT("-");

	if (UGTGameInstance* GI = GameInstancePtr.Get())
	{
		if (UGTGameFlowSubsystem* Flow = GI->GetSubsystem<UGTGameFlowSubsystem>())
		{
			if (!Flow->GetCurrentGameId().IsEmpty())
			{
				GameId = Flow->GetCurrentGameId();
				GameVer = Flow->GetCurrentGameVersion();
			}
		}
	}

	return FText::FromString(FString::Printf(
		TEXT("FPS: %.1f | Mem: %s | Game: %s (%s)"),
		Fps,
		*FGTFormatUtil::FormatBytes(static_cast<int64>(MemStats.UsedPhysical)),
		*GameId,
		*GameVer));
}
