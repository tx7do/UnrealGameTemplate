// Copyright UnrealGameTemplate. All Rights Reserved.
// 语义化版本号（SemVer）解析与比较工具。

#pragma once

#include "CoreMinimal.h"

struct UNREALGAMETEMPLATE_API FGTSemanticVersion
{
	int32 Major = 0;
	int32 Minor = 0;
	int32 Patch = 0;
	FString PreRelease;
	bool bValid = false;

	int32 Compare(const FGTSemanticVersion& Other) const;
	FString ToString() const;
};

struct UNREALGAMETEMPLATE_API FGTVersionUtils
{
	/** 解析 "1.2.3" 或 "1.2.3-beta.1"（允许可选前导 'v'/'V'）。 */
	static FGTSemanticVersion Parse(const FString& VersionString);

	/** 比较两个版本字符串：< 0 表示 A < B，0 相等，> 0 表示 A > B。非法版本按字典序兜底。 */
	static int32 Compare(const FString& A, const FString& B);

	/** Current >= MinRequired 时返回 true；MinRequired 为空时返回 true。 */
	static bool IsAtLeast(const FString& Current, const FString& MinRequired);
};
