// Copyright UnrealGameTemplate. All Rights Reserved.

#include "Common/GTAtomicFile.h"
#include "HAL/FileManager.h"
#include "HAL/PlatformFileManager.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"

FString FGTAtomicFile::GetBackupPath(const FString& FilePath)
{
	return FilePath + TEXT(".bak");
}

FString FGTAtomicFile::GetTempPath(const FString& FilePath)
{
	return FilePath + TEXT(".tmp");
}

bool FGTAtomicFile::WriteStringAtomic(const FString& FilePath, const FString& Content, bool bKeepBackup)
{
	FTCHARToUTF8 Utf8(*Content);
	TArray<uint8> Bytes;
	Bytes.Append(reinterpret_cast<const uint8*>(Utf8.Get()), Utf8.Length());
	return WriteBytesAtomic(FilePath, Bytes, bKeepBackup);
}

bool FGTAtomicFile::WriteBytesAtomic(const FString& FilePath, const TArray<uint8>& Data, bool bKeepBackup)
{
	if (FilePath.IsEmpty())
	{
		return false;
	}

	const FString Dir = FPaths::GetPath(FilePath);
	IFileManager& FileManager = IFileManager::Get();
	if (!Dir.IsEmpty() && !FileManager.DirectoryExists(*Dir))
	{
		if (!FileManager.MakeDirectory(*Dir, true))
		{
			return false;
		}
	}

	const FString TempPath = GetTempPath(FilePath);
	const FString BackupPath = GetBackupPath(FilePath);

	// 1) 先写入临时文件
	if (!FFileHelper::SaveArrayToFile(Data, *TempPath))
	{
		return false;
	}

	// 2) 若原文件存在，先更新备份文件（.bak）
	if (bKeepBackup && FileManager.FileExists(*FilePath))
	{
		FileManager.Copy(*BackupPath, *FilePath, /*bReplace=*/true, /*bEvenIfReadOnly=*/true);
	}

	// 3) 原子替换目标文件（Move with replace）
	if (!FileManager.Move(*FilePath, *TempPath, /*bReplace=*/true, /*bEvenIfReadOnly=*/true, /*bAttributes=*/false, /*bDoNotRetryOrError=*/true))
	{
		FileManager.Delete(*TempPath, false, true, true);
		return false;
	}

	return true;
}

bool FGTAtomicFile::ReadStringWithBackup(const FString& FilePath, FString& OutContent, bool& bOutRecoveredFromBackup)
{
	bOutRecoveredFromBackup = false;
	IFileManager& FileManager = IFileManager::Get();

	if (FileManager.FileExists(*FilePath))
	{
		if (FFileHelper::LoadFileToString(OutContent, *FilePath))
		{
			return true;
		}
	}

	const FString BackupPath = GetBackupPath(FilePath);
	if (FileManager.FileExists(*BackupPath))
	{
		if (FFileHelper::LoadFileToString(OutContent, *BackupPath))
		{
			bOutRecoveredFromBackup = true;
			return true;
		}
	}

	return false;
}
