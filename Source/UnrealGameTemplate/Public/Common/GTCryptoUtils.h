// Copyright UnrealGameTemplate. All Rights Reserved.
// 常用哈希 / Base64 / 可选 AES 存档加解密工具。

#pragma once

#include "CoreMinimal.h"

struct UNREALGAMETEMPLATE_API FGTCryptoUtils
{
	/** 计算字符串的 MD5 小写十六进制摘要。 */
	static FString MD5String(const FString& Input);

	/** 计算字节数组的 MD5 小写十六进制摘要。 */
	static FString MD5Bytes(const TArray<uint8>& Data);

	/** 计算字节数组的 SHA-1 小写十六进制摘要。 */
	static FString SHA1Bytes(const TArray<uint8>& Data);

	/** 使用口令派生 32 字节 AES-256 密钥并加密 UTF-8 文本，返回带魔数前缀的 Base64 字符串。 */
	static FString EncryptStringAES(const FString& PlainText, const FString& Passphrase);

	/** 解密由 EncryptStringAES 产生的密文；若输入不带魔数前缀则返回 false（调用方按明文兼容）。 */
	static bool DecryptStringAES(const FString& CipherText, const FString& Passphrase, FString& OutPlainText);

	/** 判断字符串是否由 EncryptStringAES 加密。 */
	static bool IsEncryptedPayload(const FString& Payload);
};
