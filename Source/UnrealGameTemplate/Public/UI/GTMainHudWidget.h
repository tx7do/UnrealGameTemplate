// Copyright UnrealGameTemplate. All Rights Reserved.
// 启动后默认挂载的轻量级 Slate 主界面/大厅 HUD（零 .uasset 依赖）。
// 演示：游戏清单（games.json）、多档存档切换、示例加分/重置、多语言切换、系统菜单与调试 HUD 入口。

#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"

class UGTGameInstance;

class UNREALGAMETEMPLATE_API SGTMainHudWidget : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SGTMainHudWidget) {}
		SLATE_ARGUMENT(TWeakObjectPtr<UGTGameInstance>, GameInstance)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

private:
	FString Loc(const FString& Key) const;
	FText GetScoreText() const;
	FText GetSlotText() const;
	FText GetLanguageButtonText() const;
	FText GetModeBadgeText() const;

	FReply OnAddScoreClicked();
	FReply OnResetScoreClicked();
	FReply OnCycleSlotClicked();
	FReply OnToggleLanguageClicked();
	FReply OnOpenMenuClicked();
	FReply OnToggleDebugHudClicked();
	FReply OnEnterGameClicked(FString GameId);

	TWeakObjectPtr<UGTGameInstance> GameInstancePtr;
};
