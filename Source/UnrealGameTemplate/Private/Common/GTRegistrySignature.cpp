// Copyright UnrealGameTemplate. All Rights Reserved.

#include "Common/GTRegistrySignature.h"
#include "Misc/SecureHash.h"

namespace
{
	void ComputeSha1(const uint8* Data, int32 Len, uint8 OutDigest[20])
	{
		FSHA1::HashBuffer(Data, Len, OutDigest);
	}
}

FString FGTRegistrySignature::ComputeHmacSha1Hex(const FString& Payload, const FString& SecretKey)
{
	static constexpr int32 BlockSize = 64;
	FTCHARToUTF8 KeyUtf8(*SecretKey);
	FTCHARToUTF8 MsgUtf8(*Payload);

	uint8 KeyBlock[BlockSize];
	FMemory::Memzero(KeyBlock, BlockSize);

	if (KeyUtf8.Length() > BlockSize)
	{
		ComputeSha1(reinterpret_cast<const uint8*>(KeyUtf8.Get()), KeyUtf8.Length(), KeyBlock);
	}
	else if (KeyUtf8.Length() > 0)
	{
		FMemory::Memcpy(KeyBlock, KeyUtf8.Get(), KeyUtf8.Length());
	}

	uint8 InnerPad[BlockSize];
	uint8 OuterPad[BlockSize];
	for (int32 i = 0; i < BlockSize; ++i)
	{
		InnerPad[i] = KeyBlock[i] ^ 0x36;
		OuterPad[i] = KeyBlock[i] ^ 0x5c;
	}

	TArray<uint8> InnerData;
	InnerData.Reserve(BlockSize + MsgUtf8.Length());
	InnerData.Append(InnerPad, BlockSize);
	if (MsgUtf8.Length() > 0)
	{
		InnerData.Append(reinterpret_cast<const uint8*>(MsgUtf8.Get()), MsgUtf8.Length());
	}

	uint8 InnerDigest[20];
	ComputeSha1(InnerData.GetData(), InnerData.Num(), InnerDigest);

	uint8 OuterData[BlockSize + 20];
	FMemory::Memcpy(OuterData, OuterPad, BlockSize);
	FMemory::Memcpy(OuterData + BlockSize, InnerDigest, 20);

	uint8 FinalDigest[20];
	ComputeSha1(OuterData, BlockSize + 20, FinalDigest);

	return BytesToHex(FinalDigest, 20).ToLower();
}

bool FGTRegistrySignature::ConstantTimeEquals(const FString& A, const FString& B)
{
	const FString NormA = A.TrimStartAndEnd().ToLower();
	const FString NormB = B.TrimStartAndEnd().ToLower();
	if (NormA.Len() != NormB.Len())
	{
		return false;
	}
	uint32 Diff = 0;
	for (int32 i = 0; i < NormA.Len(); ++i)
	{
		Diff |= static_cast<uint32>(NormA[i] ^ NormB[i]);
	}
	return Diff == 0;
}

bool FGTRegistrySignature::Verify(const FString& Payload, const FString& SignatureHex, const FString& SecretKey)
{
	if (SecretKey.IsEmpty())
	{
		return true;
	}
	if (SignatureHex.IsEmpty())
	{
		return false;
	}
	return ConstantTimeEquals(ComputeHmacSha1Hex(Payload, SecretKey), SignatureHex);
}
