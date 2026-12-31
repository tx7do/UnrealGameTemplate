// Copyright UnrealGameTemplate. All Rights Reserved.

#include "Common/GTFormatUtil.h"

FString FGTFormatUtil::FormatBytes(int64 Bytes)
{
	if (Bytes < 0) Bytes = 0;
	static const double KB = 1024.0;
	static const double MB = KB * 1024.0;
	static const double GB = MB * 1024.0;

	if (Bytes >= GB)
	{
		return FString::Printf(TEXT("%.2f GB"), Bytes / GB);
	}
	if (Bytes >= MB)
	{
		return FString::Printf(TEXT("%.2f MB"), Bytes / MB);
	}
	if (Bytes >= KB)
	{
		return FString::Printf(TEXT("%.1f KB"), Bytes / KB);
	}
	return FString::Printf(TEXT("%lld B"), Bytes);
}

FString FGTFormatUtil::FormatDuration(double Seconds)
{
	if (Seconds < 0.0) Seconds = 0.0;
	const int64 Total = static_cast<int64>(FMath::FloorToDouble(Seconds));
	const int64 Hours = Total / 3600;
	const int64 Minutes = (Total % 3600) / 60;
	const int64 Secs = Total % 60;

	if (Hours > 0)
	{
		return FString::Printf(TEXT("%02lld:%02lld:%02lld"), Hours, Minutes, Secs);
	}
	return FString::Printf(TEXT("%02lld:%02lld"), Minutes, Secs);
}
