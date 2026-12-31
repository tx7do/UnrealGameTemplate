// Copyright UnrealGameTemplate. All Rights Reserved.
// 字节大小、时长等通用格式化工具。

#pragma once

#include "CoreMinimal.h"

struct UNREALGAMETEMPLATE_API FGTFormatUtil
{
	/** 将字节数格式化为人类可读字符串（B / KB / MB / GB）。 */
	static FString FormatBytes(int64 Bytes);

	/** 将秒数格式化为 mm:ss 或 hh:mm:ss。 */
	static FString FormatDuration(double Seconds);
};
