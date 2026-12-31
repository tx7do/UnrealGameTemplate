// Copyright UnrealGameTemplate. All Rights Reserved.
// 独立设置面板（Slate，零 .uasset 依赖）：音乐 / 音效 / 震动 / 帧率上限 / 语言 / 清空当前存档槽。

#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"

class UGTGameInstance;

class UNREALGAMETEMPLATE_API SGTSettingsPanelWidget : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SGTSettingsPanelWidget) {}
		SLATE_ARGUMENT(TWeakObjectPtr<UGTGameInstance>, GameInstance)
		SLATE_EVENT(FSimpleDelegate, OnClose)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

private:
	FString Loc(const FString& Key) const;
	FReply OnToggleMusic();
	FReply OnToggleSfx();
	FReply OnToggleVibration();
	FReply OnCycleFps();
	FReply OnToggleLanguage();
	FReply OnClearSlot();
	FReply OnCloseClicked();

	TWeakObjectPtr<UGTGameInstance> GameInstancePtr;
	FSimpleDelegate OnCloseDelegate;
	FString StatusNotice;
};
