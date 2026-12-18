#include "HelloEditorModule.h"

#include "Modules/ModuleManager.h"

DEFINE_LOG_CATEGORY(LogHelloEditor);

void FHelloEditorModule::StartupModule()
{
	// 编辑器启动时执行一次。D2 会在这里注册菜单项。
	UE_LOG(LogHelloEditor, Warning, TEXT("[HelloEditor] 编辑器模块已加载（StartupModule）"));
}

void FHelloEditorModule::ShutdownModule()
{
	// 编辑器关闭时执行一次。注册了什么就要在这里撤掉什么。
	UE_LOG(LogHelloEditor, Warning, TEXT("[HelloEditor] 编辑器模块卸载（ShutdownModule）"));
}

IMPLEMENT_MODULE(FHelloEditorModule, HelloEditor)
