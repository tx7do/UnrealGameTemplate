// Copyright UnrealGameTemplate. All Rights Reserved.

#include "Core/GTGameRegistry.h"
#include "Dom/JsonObject.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"

bool FGTGameRegistry::ParseFromJson(const FString& JsonString, FGTGameRegistry& OutRegistry, FString& OutError)
{
	OutRegistry = FGTGameRegistry();
	TSharedPtr<FJsonObject> Root;
	TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JsonString);
	if (!FJsonSerializer::Deserialize(Reader, Root) || !Root.IsValid())
	{
		OutError = TEXT("Failed to parse games.json as JSON object.");
		return false;
	}

	if (Root->HasTypedField<EJson::Number>(TEXT("schemaVersion")))
	{
		OutRegistry.SchemaVersion = static_cast<int32>(Root->GetNumberField(TEXT("schemaVersion")));
	}
	Root->TryGetStringField(TEXT("minAppVersion"), OutRegistry.MinAppVersion);

	const TArray<TSharedPtr<FJsonValue>>* GamesArr = nullptr;
	if (!Root->TryGetArrayField(TEXT("games"), GamesArr) || !GamesArr)
	{
		OutError = TEXT("Missing or invalid 'games' array in games.json.");
		return false;
	}

	TSet<FString> SeenIds;
	for (const TSharedPtr<FJsonValue>& Val : *GamesArr)
	{
		const TSharedPtr<FJsonObject>* ObjPtr = nullptr;
		if (!Val.IsValid() || !Val->TryGetObject(ObjPtr) || !ObjPtr || !ObjPtr->IsValid())
		{
			continue;
		}
		const TSharedPtr<FJsonObject>& Obj = *ObjPtr;

		FGTGameEntry Entry;
		Obj->TryGetStringField(TEXT("id"), Entry.Id);
		if (Entry.Id.IsEmpty())
		{
			OutError = TEXT("Game entry is missing required 'id' field.");
			return false;
		}
		if (SeenIds.Contains(Entry.Id))
		{
			OutError = FString::Printf(TEXT("Duplicate game id '%s' in games.json."), *Entry.Id);
			return false;
		}
		SeenIds.Add(Entry.Id);

		Obj->TryGetStringField(TEXT("name"), Entry.Name);
		Obj->TryGetStringField(TEXT("nameEn"), Entry.NameEn);
		if (!Obj->TryGetStringField(TEXT("version"), Entry.Version) || Entry.Version.IsEmpty())
		{
			Entry.Version = TEXT("1.0.0");
		}
		Obj->TryGetStringField(TEXT("entryMap"), Entry.EntryMap);
		Obj->TryGetStringField(TEXT("description"), Entry.Description);
		if (Obj->HasTypedField<EJson::Number>(TEXT("chunkId")))
		{
			Entry.ChunkId = static_cast<int32>(Obj->GetNumberField(TEXT("chunkId")));
		}
		if (Obj->HasTypedField<EJson::Boolean>(TEXT("enabled")))
		{
			Entry.bEnabled = Obj->GetBoolField(TEXT("enabled"));
		}

		OutRegistry.Games.Add(Entry);
	}

	return true;
}

bool FGTGameRegistry::LoadFromContent(FGTGameRegistry& OutRegistry, FString& OutError, const FString& RelativePath)
{
	const FString FullPath = FPaths::Combine(FPaths::ProjectContentDir(), RelativePath);
	FString JsonString;
	if (!FFileHelper::LoadFileToString(JsonString, *FullPath))
	{
		OutError = FString::Printf(TEXT("Could not read game registry file: %s"), *FullPath);
		return false;
	}
	return ParseFromJson(JsonString, OutRegistry, OutError);
}

TArray<FGTGameEntry> FGTGameRegistry::GetEnabledGames() const
{
	TArray<FGTGameEntry> Result;
	for (const FGTGameEntry& Entry : Games)
	{
		if (Entry.bEnabled)
		{
			Result.Add(Entry);
		}
	}
	return Result;
}

const FGTGameEntry* FGTGameRegistry::FindById(const FString& GameId) const
{
	for (const FGTGameEntry& Entry : Games)
	{
		if (Entry.Id == GameId)
		{
			return &Entry;
		}
	}
	return nullptr;
}
