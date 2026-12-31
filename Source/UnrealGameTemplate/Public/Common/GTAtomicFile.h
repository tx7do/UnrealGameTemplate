// Copyright UnrealGameTemplate. All Rights Reserved.
// 原子文件写入（.tmp 写入 → 旧文件备为 .bak → 原子替换）与备份恢复工具。

#pragma once

#include "CoreMinimal.h"

struct UNREALGAMETEMPLATE_API FGTAtomicFile
{
	/** 原子写入 UTF-8 文本：先写 .tmp，备份原文件为 .bak，再替换为目标文件。 */
	static bool WriteStringAtomic(const FString& FilePath, const FString& Content, bool bKeepBackup = true);

	/** 原子写入二进制数据。 */
	static bool WriteBytesAtomic(const FString& FilePath, const TArray<uint8>& Data, bool bKeepBackup = true);

	/** 读取文本文件；若主文件不存在或损坏（由调用方或 bFallbackToBackup 判定），尝试从 .bak 恢复。 */
	static bool ReadStringWithBackup(const FString& FilePath, FString& OutContent, bool& bOutRecoveredFromBackup);

	/** 获取备份文件路径（<FilePath>.bak）。 */
	static FString GetBackupPath(const FString& FilePath);

	/** 获取临时文件路径（<FilePath>.tmp）。 */
	static FString GetTempPath(const FString& FilePath);
};
