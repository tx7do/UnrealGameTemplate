// Copyright UnrealGameTemplate. All Rights Reserved.

#include "Core/GTSaveSubsystem.h"
#include "Common/GTAtomicFile.h"
#include "Common/GTCryptoUtils.h"
#include "Dom/JsonObject.h"
#include "HAL/FileManager.h"
#include "Misc/Paths.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonWriter.h"

void UGTSaveSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	FString SlotStr;
	bool bRecovered = false;
	if (FGTAtomicFile::ReadStringWithBackup(GetActiveSlotMetaPath(), SlotStr, bRecovered))
	{
		ActiveSlot = FMath::Clamp(FCString::Atoi(*SlotStr.TrimStartAndEnd()), MinSlot, MaxSlot);
	}
}

FString UGTSaveSubsystem::GetSlotDir(int32 SlotIndex)
{
	const int32 SafeSlot = FMath::Clamp(SlotIndex, MinSlot, MaxSlot);
	const FString BaseDir = FPaths::Combine(FPaths::ProjectSavedDir(), TEXT("SaveGames"));
	if (SafeSlot == 0)
	{
		return BaseDir;
	}
	return FPaths::Combine(BaseDir, FString::Printf(TEXT("slot_%d"), SafeSlot));
}

FString UGTSaveSubsystem::GetFilePath(int32 SlotIndex, const FString& Key)
{
	return FPaths::Combine(GetSlotDir(SlotIndex), Key + TEXT(".json"));
}

FString UGTSaveSubsystem::GetActiveSlotMetaPath()
{
	return FPaths::Combine(FPaths::ProjectSavedDir(), TEXT("SaveGames"), TEXT("active_slot.txt"));
}

void UGTSaveSubsystem::SwitchSlot(int32 SlotIndex)
{
	const int32 Clamped = FMath::Clamp(SlotIndex, MinSlot, MaxSlot);
	if (ActiveSlot != Clamped)
	{
		ActiveSlot = Clamped;
		FGTAtomicFile::WriteStringAtomic(GetActiveSlotMetaPath(), FString::FromInt(ActiveSlot), true);
		OnSlotChanged.Broadcast(ActiveSlot);
	}
}

void UGTSaveSubsystem::SetEncryptionKey(const FString& Passphrase)
{
	EncryptionKey = Passphrase;
}

bool UGTSaveSubsystem::SaveString(const FString& Key, const FString& JsonContent)
{
	return SaveStringToSlot(ActiveSlot, Key, JsonContent);
}

bool UGTSaveSubsystem::SaveStringToSlot(int32 SlotIndex, const FString& Key, const FString& JsonContent)
{
	if (Key.IsEmpty())
	{
		return false;
	}
	const FString Path = GetFilePath(ResolveSlot(SlotIndex), Key);
	const FString Payload = EncryptionKey.IsEmpty()
		? JsonContent
		: FGTCryptoUtils::EncryptStringAES(JsonContent, EncryptionKey);
	return FGTAtomicFile::WriteStringAtomic(Path, Payload, true);
}

bool UGTSaveSubsystem::LoadString(const FString& Key, FString& OutJsonContent)
{
	return LoadStringFromSlot(ActiveSlot, Key, OutJsonContent);
}

bool UGTSaveSubsystem::LoadStringFromSlot(int32 SlotIndex, const FString& Key, FString& OutJsonContent)
{
	if (Key.IsEmpty())
	{
		return false;
	}
	const FString Path = GetFilePath(ResolveSlot(SlotIndex), Key);
	FString Raw;
	bool bRecovered = false;
	if (!FGTAtomicFile::ReadStringWithBackup(Path, Raw, bRecovered))
	{
		return false;
	}

	if (FGTCryptoUtils::IsEncryptedPayload(Raw))
	{
		if (EncryptionKey.IsEmpty())
		{
			return false;
		}
		if (!FGTCryptoUtils::DecryptStringAES(Raw, EncryptionKey, OutJsonContent))
		{
			return false;
		}
	}
	else
	{
		// 兼容旧的明文存档；下次 Save 时自动升级为密文
		OutJsonContent = Raw;
	}

	return true;
}

bool UGTSaveSubsystem::SaveVersioned(const FString& Key, const FString& DataJson, int32 Version, int32 SlotIndex)
{
	TSharedRef<FJsonObject> Wrapper = MakeShared<FJsonObject>();
	Wrapper->SetNumberField(TEXT("__version"), Version);
	Wrapper->SetStringField(TEXT("data"), DataJson);

	FString Output;
	TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&Output);
	if (!FJsonSerializer::Serialize(Wrapper, Writer))
	{
		return false;
	}
	return SaveStringToSlot(ResolveSlot(SlotIndex), Key, Output);
}

bool UGTSaveSubsystem::LoadVersioned(const FString& Key, int32 TargetVersion, FString& OutDataJson, FGTSaveMigrationFunc Migrate, int32 SlotIndex)
{
	FString RawJson;
	if (!LoadStringFromSlot(ResolveSlot(SlotIndex), Key, RawJson))
	{
		return false;
	}

	int32 LoadedVersion = 0;
	FString DataPayload = RawJson;

	TSharedPtr<FJsonObject> Wrapper;
	TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(RawJson);
	if (FJsonSerializer::Deserialize(Reader, Wrapper) && Wrapper.IsValid()
		&& Wrapper->HasTypedField<EJson::Number>(TEXT("__version"))
		&& Wrapper->HasTypedField<EJson::String>(TEXT("data")))
	{
		LoadedVersion = static_cast<int32>(Wrapper->GetNumberField(TEXT("__version")));
		DataPayload = Wrapper->GetStringField(TEXT("data"));
	}

	if (LoadedVersion < TargetVersion)
	{
		if (!Migrate)
		{
			return false;
		}
		while (LoadedVersion < TargetVersion)
		{
			if (!Migrate(LoadedVersion, DataPayload))
			{
				return false;
			}
			LoadedVersion++;
		}
	}

	OutDataJson = DataPayload;
	return true;
}

bool UGTSaveSubsystem::SlotHasAny(int32 SlotIndex) const
{
	const FString Dir = GetSlotDir(SlotIndex);
	TArray<FString> Found;
	IFileManager::Get().FindFiles(Found, *FPaths::Combine(Dir, TEXT("*.json")), true, false);
	if (SlotIndex == 0)
	{
		Found.Remove(TEXT("player_settings.json"));
	}
	return Found.Num() > 0;
}

TArray<int32> UGTSaveSubsystem::ListSlots() const
{
	TArray<int32> Slots;
	Slots.Add(0); // 槽 0 恒存在
	for (int32 i = 1; i <= MaxSlot; ++i)
	{
		if (SlotHasAny(i))
		{
			Slots.Add(i);
		}
	}
	return Slots;
}

bool UGTSaveSubsystem::DeleteSlot(int32 SlotIndex)
{
	const int32 SafeSlot = FMath::Clamp(SlotIndex, MinSlot, MaxSlot);
	const FString Dir = GetSlotDir(SafeSlot);
	IFileManager& FM = IFileManager::Get();
	if (SafeSlot == 0)
	{
		TArray<FString> Files;
		FM.FindFiles(Files, *FPaths::Combine(Dir, TEXT("*.json")), true, false);
		for (const FString& File : Files)
		{
			if (File == TEXT("player_settings.json")) continue;
			FM.Delete(*FPaths::Combine(Dir, File), false, true, true);
		}
		return true;
	}
	return FM.DeleteDirectory(*Dir, false, true);
}

bool UGTSaveSubsystem::DeleteKey(const FString& Key, int32 SlotIndex)
{
	const FString Path = GetFilePath(ResolveSlot(SlotIndex), Key);
	IFileManager& FM = IFileManager::Get();
	FM.Delete(*FGTAtomicFile::GetBackupPath(Path), false, true, true);
	return FM.Delete(*Path, false, true, true);
}
