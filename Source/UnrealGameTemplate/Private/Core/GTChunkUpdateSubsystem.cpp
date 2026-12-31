// Copyright UnrealGameTemplate. All Rights Reserved.

#include "Core/GTChunkUpdateSubsystem.h"
#include "ChunkDownloader.h"
#include "UnrealGameTemplate.h"

void UGTChunkUpdateSubsystem::Deinitialize()
{
	if (bInitialized)
	{
		FChunkDownloader::Shutdown();
		bInitialized = false;
	}
	Super::Deinitialize();
}

bool UGTChunkUpdateSubsystem::InitializeDownloader(const FString& DeploymentName, const FString& ContentBuildId)
{
	if (bInitialized)
	{
		return true;
	}
	if (DeploymentName.IsEmpty() || ContentBuildId.IsEmpty())
	{
		UE_LOG(LogGameTemplate, Warning, TEXT("[ChunkUpdate] DeploymentName and ContentBuildId must not be empty."));
		return false;
	}

	TSharedRef<FChunkDownloader> Downloader = FChunkDownloader::GetOrCreate();
	Downloader->Initialize(DeploymentName, 8);
	Downloader->LoadCachedBuild(DeploymentName);
	bInitialized = true;
	UE_LOG(LogGameTemplate, Log, TEXT("[ChunkUpdate] Initialized ChunkDownloader: deployment=%s build=%s"),
		*DeploymentName, *ContentBuildId);
	return true;
}

void UGTChunkUpdateSubsystem::UpdateBuildManifest(const FString& ContentBuildId)
{
	if (!bInitialized)
	{
		UE_LOG(LogGameTemplate, Warning, TEXT("[ChunkUpdate] UpdateBuildManifest called before InitializeDownloader."));
		return;
	}

	TSharedPtr<FChunkDownloader> Downloader = FChunkDownloader::Get();
	if (!Downloader.IsValid())
	{
		return;
	}

	Downloader->UpdateBuild(TEXT("Default"), ContentBuildId, [this](bool bSuccess)
	{
		UE_LOG(LogGameTemplate, Log, TEXT("[ChunkUpdate] UpdateBuild finished: success=%d"), bSuccess ? 1 : 0);
	});
}

void UGTChunkUpdateSubsystem::MountChunk(int32 ChunkId)
{
	if (ChunkId <= 0)
	{
		// Chunk 0 随主包内置，无需下载
		OnChunkMounted.Broadcast(ChunkId, true);
		return;
	}

	if (!bInitialized)
	{
		UE_LOG(LogGameTemplate, Warning, TEXT("[ChunkUpdate] MountChunk(%d) called before InitializeDownloader."), ChunkId);
		OnChunkMounted.Broadcast(ChunkId, false);
		return;
	}

	TSharedPtr<FChunkDownloader> Downloader = FChunkDownloader::Get();
	if (!Downloader.IsValid())
	{
		OnChunkMounted.Broadcast(ChunkId, false);
		return;
	}

	Downloader->MountChunk(ChunkId, [this, ChunkId](bool bSuccess)
	{
		UE_LOG(LogGameTemplate, Log, TEXT("[ChunkUpdate] MountChunk(%d) result=%d"), ChunkId, bSuccess ? 1 : 0);
		OnChunkMounted.Broadcast(ChunkId, bSuccess);
	});
}

float UGTChunkUpdateSubsystem::GetLoadingProgress() const
{
	if (!bInitialized)
	{
		return 0.0f;
	}
	TSharedPtr<FChunkDownloader> Downloader = FChunkDownloader::Get();
	if (!Downloader.IsValid())
	{
		return 0.0f;
	}
	const FChunkDownloader::FStats Stats = Downloader->GetLoadingStats();
	if (Stats.TotalBytesToDownload <= 0)
	{
		return 1.0f;
	}
	return FMath::Clamp(static_cast<float>(Stats.BytesDownloaded) / static_cast<float>(Stats.TotalBytesToDownload), 0.0f, 1.0f);
}
