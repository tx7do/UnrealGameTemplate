// Copyright UnrealGameTemplate. All Rights Reserved.

#include "Common/GTVersionUtils.h"

int32 FGTSemanticVersion::Compare(const FGTSemanticVersion& Other) const
{
	if (Major != Other.Major) return Major < Other.Major ? -1 : 1;
	if (Minor != Other.Minor) return Minor < Other.Minor ? -1 : 1;
	if (Patch != Other.Patch) return Patch < Other.Patch ? -1 : 1;

	// 无预发布标签 > 有预发布标签（1.0.0 > 1.0.0-alpha）
	if (PreRelease.IsEmpty() != Other.PreRelease.IsEmpty())
	{
		return PreRelease.IsEmpty() ? 1 : -1;
	}
	if (PreRelease != Other.PreRelease)
	{
		return PreRelease < Other.PreRelease ? -1 : 1;
	}
	return 0;
}

FString FGTSemanticVersion::ToString() const
{
	if (!PreRelease.IsEmpty())
	{
		return FString::Printf(TEXT("%d.%d.%d-%s"), Major, Minor, Patch, *PreRelease);
	}
	return FString::Printf(TEXT("%d.%d.%d"), Major, Minor, Patch);
}

FGTSemanticVersion FGTVersionUtils::Parse(const FString& VersionString)
{
	FGTSemanticVersion Result;
	FString S = VersionString.TrimStartAndEnd();
	if (S.StartsWith(TEXT("v")) || S.StartsWith(TEXT("V")))
	{
		S.RightChopInline(1);
	}

	// 去掉 build metadata (+...)
	int32 PlusIdx = INDEX_NONE;
	if (S.FindChar(TEXT('+'), PlusIdx))
	{
		S.LeftInline(PlusIdx);
	}

	// 拆分 pre-release (-...)
	int32 DashIdx = INDEX_NONE;
	if (S.FindChar(TEXT('-'), DashIdx))
	{
		Result.PreRelease = S.Mid(DashIdx + 1);
		S.LeftInline(DashIdx);
	}

	TArray<FString> Parts;
	S.ParseIntoArray(Parts, TEXT("."), false);
	if (Parts.Num() < 1 || Parts.Num() > 3)
	{
		return Result;
	}

	auto ParseNonNegInt = [](const FString& In, int32& OutVal) -> bool
	{
		if (In.IsEmpty()) return false;
		for (TCHAR C : In)
		{
			if (!FChar::IsDigit(C)) return false;
		}
		OutVal = FCString::Atoi(*In);
		return OutVal >= 0;
	};

	if (!ParseNonNegInt(Parts[0], Result.Major)) return Result;
	if (Parts.Num() >= 2 && !ParseNonNegInt(Parts[1], Result.Minor)) return Result;
	if (Parts.Num() >= 3 && !ParseNonNegInt(Parts[2], Result.Patch)) return Result;

	Result.bValid = true;
	return Result;
}

int32 FGTVersionUtils::Compare(const FString& A, const FString& B)
{
	const FGTSemanticVersion VA = Parse(A);
	const FGTSemanticVersion VB = Parse(B);
	if (VA.bValid && VB.bValid)
	{
		return VA.Compare(VB);
	}
	if (A == B) return 0;
	return A < B ? -1 : 1;
}

bool FGTVersionUtils::IsAtLeast(const FString& Current, const FString& MinRequired)
{
	if (MinRequired.TrimStartAndEnd().IsEmpty())
	{
		return true;
	}
	return Compare(Current, MinRequired) >= 0;
}
