// Copyright UnrealGameTemplate. All Rights Reserved.
// 编辑器扩展模块：在 UE 顶部菜单注册「GameTemplate」工具菜单（诊断体检 / 清理热更缓存 / 清理存档 / 打开配置目录）。

#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

class FUnrealGameTemplateEditorModule : public IModuleInterface
{
public:
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;

private:
	void RegisterMenus();
	void RunDiagnostics();
	void ClearHotUpdateCache();
	void ClearSaveDirectory();
	void OpenSavedDirectory();
};
