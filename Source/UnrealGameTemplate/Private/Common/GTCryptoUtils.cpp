// Copyright UnrealGameTemplate. All Rights Reserved.

#include "Common/GTCryptoUtils.h"
#include "Misc/AES.h"
#include "Misc/Base64.h"
#include "Misc/SecureHash.h"

namespace
{
	static constexpr const TCHAR* EncryptedMagicPrefix = TEXT("UGT_AES1:");

	void DeriveAes256Key(const FString& Passphrase, uint8 OutKey[32])
	{
		FTCHARToUTF8 Utf8(*Passphrase);
		// 用两段加盐 SHA-1 拼成确定性的 32 字节密钥（仅用于存档防随手篡改）
		uint8 DigestA[20] = {0};
		uint8 DigestB[20] = {0};

		const FString SaltA = TEXT("UGT:KEY:A:") + Passphrase;
		const FString SaltB = TEXT("UGT:KEY:B:") + Passphrase;
		FTCHARToUTF8 Utf8A(*SaltA);
		FTCHARToUTF8 Utf8B(*SaltB);

		FSHA1::HashBuffer(Utf8A.Get(), Utf8A.Length(), DigestA);
		FSHA1::HashBuffer(Utf8B.Get(), Utf8B.Length(), DigestB);

		FMemory::Memcpy(OutKey, DigestA, 20);
		FMemory::Memcpy(OutKey + 20, DigestB, 12);
	}
}

FString FGTCryptoUtils::MD5String(const FString& Input)
{
	FTCHARToUTF8 Utf8(*Input);
	TArray<uint8> Data;
	Data.Append(reinterpret_cast<const uint8*>(Utf8.Get()), Utf8.Length());
	return MD5Bytes(Data);
}

FString FGTCryptoUtils::MD5Bytes(const TArray<uint8>& Data)
{
	FMD5 Md5;
	if (Data.Num() > 0)
	{
		Md5.Update(Data.GetData(), Data.Num());
	}
	uint8 Digest[16];
	Md5.Final(Digest);
	return BytesToHex(Digest, 16).ToLower();
}

FString FGTCryptoUtils::SHA1Bytes(const TArray<uint8>& Data)
{
	uint8 Digest[20];
	FSHA1::HashBuffer(Data.Num() > 0 ? Data.GetData() : nullptr, Data.Num(), Digest);
	return BytesToHex(Digest, 20).ToLower();
}

bool FGTCryptoUtils::IsEncryptedPayload(const FString& Payload)
{
	return Payload.StartsWith(EncryptedMagicPrefix);
}

FString FGTCryptoUtils::EncryptStringAES(const FString& PlainText, const FString& Passphrase)
{
	if (Passphrase.IsEmpty())
	{
		return PlainText;
	}

	uint8 Key[32];
	DeriveAes256Key(Passphrase, Key);

	FTCHARToUTF8 Utf8(*PlainText);
	const int32 PlainLen = Utf8.Length();

	// 4 字节原始长度头 + UTF-8 数据，PKCS 零填充到 16 字节块边界
	const int32 UnpaddedLen = 4 + PlainLen;
	const int32 PaddedLen = ((UnpaddedLen + FAES::AESBlockSize - 1) / FAES::AESBlockSize) * FAES::AESBlockSize;

	TArray<uint8> Buffer;
	Buffer.SetNumZeroed(PaddedLen);
	FMemory::Memcpy(Buffer.GetData(), &PlainLen, 4);
	if (PlainLen > 0)
	{
		FMemory::Memcpy(Buffer.GetData() + 4, Utf8.Get(), PlainLen);
	}

	FAES::EncryptData(Buffer.GetData(), Buffer.Num(), Key, 32);
	return FString(EncryptedMagicPrefix) + FBase64::Encode(Buffer);
}

bool FGTCryptoUtils::DecryptStringAES(const FString& CipherText, const FString& Passphrase, FString& OutPlainText)
{
	if (!IsEncryptedPayload(CipherText) || Passphrase.IsEmpty())
	{
		return false;
	}

	const FString Base64Part = CipherText.Mid(FCString::Strlen(EncryptedMagicPrefix));
	TArray<uint8> Buffer;
	if (!FBase64::Decode(Base64Part, Buffer) || Buffer.Num() < FAES::AESBlockSize || (Buffer.Num() % FAES::AESBlockSize) != 0)
	{
		return false;
	}

	uint8 Key[32];
	DeriveAes256Key(Passphrase, Key);
	FAES::DecryptData(Buffer.GetData(), Buffer.Num(), Key, 32);

	int32 PlainLen = 0;
	FMemory::Memcpy(&PlainLen, Buffer.GetData(), 4);
	if (PlainLen < 0 || PlainLen > Buffer.Num() - 4)
	{
		return false;
	}

	TArray<uint8> Utf8Bytes;
	Utf8Bytes.Reserve(PlainLen + 1);
	if (PlainLen > 0)
	{
		Utf8Bytes.Append(Buffer.GetData() + 4, PlainLen);
	}
	Utf8Bytes.Add(0);

	OutPlainText = FString(UTF8_TO_TCHAR(reinterpret_cast<const char*>(Utf8Bytes.GetData())));
	return true;
}
