#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleInterface.h"

/** HelloEditor 插件日志类别 */
DECLARE_LOG_CATEGORY_EXTERN(LogHelloEditor, Log, All);

/**
 * W10：编辑器模块。
 *
 * 和 HelloKit 的模块类不同：这里继承 IModuleInterface，
 * 自己实现 StartupModule / ShutdownModule，因为编辑器模块要做的事
 * （注册菜单、挂工具栏按钮……）都得在"编辑器启动时"做。
 */
class FHelloEditorModule : public IModuleInterface
{
public:
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;

private:
	/** 注册菜单项（W10 D2） */
	void RegisterMenus();

	/** 菜单项的命令：先在日志里打一行（D3 换成真正的批量操作） */
	void OnPlaceBlocksClicked();
};
