// Copyright UnrealGameTemplate. All Rights Reserved.
// ChunkDownloader 封装子系统：支持按 chunkId 下载与挂载游戏分包（配合多游戏矩阵按需下载）。

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GTChunkUpdateSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnGTChunkOperationComplete, int32, ChunkId, bool, bSuccess);

UCLASS()
class UNREALGAMETEMPLATE_API UGTChunkUpdateSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Deinitialize() override;

	/** 初始化 ChunkDownloader 运行时（如 DeploymentName="Windows", ContentBuildId="1.0.0"）。 */
	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Chunk")
	bool InitializeDownloader(const FString& DeploymentName, const FString& ContentBuildId);

	/** 是否已初始化。 */
	UFUNCTION(BlueprintPure, Category = "GameTemplate|Chunk")
	bool IsDownloaderInitialized() const { return bInitialized; }

	/** 拉取远程 BuildManifest 并更新本地清单缓存。 */
	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Chunk")
	void UpdateBuildManifest(const FString& ContentBuildId);

	/** 挂载指定 chunkId（若缺失则先触发下载）。 */
	UFUNCTION(BlueprintCallable, Category = "GameTemplate|Chunk")
	void MountChunk(int32 ChunkId);

	/** 查询当前 Chunk 下载/挂载进度（0.0 ~ 1.0）。 */
	UFUNCTION(BlueprintPure, Category = "GameTemplate|Chunk")
	float GetLoadingProgress() const;

	UPROPERTY(BlueprintAssignable, Category = "GameTemplate|Chunk")
	FOnGTChunkOperationComplete OnChunkMounted;

private:
	bool bInitialized = false;
};
