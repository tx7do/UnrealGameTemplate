// Copyright UnrealGameTemplate. All Rights Reserved.
// 清单完整性签名校验（RFC 2104 HMAC-SHA1 + 常量时间比较，防 games.json 被篡改）。

#pragma once

#include "CoreMinimal.h"

struct UNREALGAMETEMPLATE_API FGTRegistrySignature
{
	/** 计算 UTF-8 文本的 HMAC-SHA1 小写十六进制签名。 */
	static FString ComputeHmacSha1Hex(const FString& Payload, const FString& SecretKey);

	/** 常量时间比较两个签名字符串（忽略大小写）。 */
	static bool ConstantTimeEquals(const FString& A, const FString& B);

	/** 校验清单内容与给定签名是否匹配。若 SecretKey 为空则跳过校验并返回 true。 */
	static bool Verify(const FString& Payload, const FString& SignatureHex, const FString& SecretKey);
};
