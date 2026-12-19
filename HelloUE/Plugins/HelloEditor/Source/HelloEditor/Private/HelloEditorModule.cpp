#include "HelloEditorModule.h"

#include "Modules/ModuleManager.h"
#include "ToolMenus.h"

DEFINE_LOG_CATEGORY(LogHelloEditor);

void FHelloEditorModule::StartupModule()
{
	UE_LOG(LogHelloEditor, Warning, TEXT("[HelloEditor] 编辑器模块已加载（StartupModule）"));

	// 菜单项不能马上注册：编辑器的主菜单要等编辑器把 ToolMenus 初始化完才有。
	// RegisterStartupCallback 就是"等编辑器的菜单系统准备好了再调我"。
	UToolMenus::RegisterStartupCallback(
		FSimpleMulticastDelegate::FDelegate::CreateRaw(this, &FHelloEditorModule::RegisterMenus));
}

void FHelloEditorModule::ShutdownModule()
{
	// 注册了什么，就撤掉什么。
	UToolMenus::UnRegisterStartupCallback(this);
	UToolMenus::UnregisterOwner(this);

	UE_LOG(LogHelloEditor, Warning, TEXT("[HelloEditor] 编辑器模块卸载（ShutdownModule）"));
}

void FHelloEditorModule::RegisterMenus()
{
	// OwnerScoped 让这次注册归属于当前模块（this），
	// 以后 UnregisterOwner(this) 就能把我们注册的所有东西一次性撤掉。
	FToolMenuOwnerScoped OwnerScoped(this);

	UToolMenu* ToolsMenu = UToolMenus::Get()->ExtendMenu(TEXT("LevelEditor.MainMenu.Tools"));
	if (ToolsMenu == nullptr)
	{
		UE_LOG(LogHelloEditor, Warning, TEXT("[HelloEditor] 找不到 Tools 菜单，跳过注册"));
		return;
	}

	// 注意：只传一个参数的分区没有标题（菜单里只会多一条分隔线，看不到"HelloUE"字样）。
	// 必须用带 Label 的重载，标题才会显示出来。
	FToolMenuSection& Section = ToolsMenu->FindOrAddSection(
		TEXT("HelloUE"), FText::FromString(TEXT("HelloUE")));
	Section.AddMenuEntry(
		TEXT("HelloUE_PlaceBlocks"),
		FText::FromString(TEXT("批量放方块")),
		FText::FromString(TEXT("在选中物体周围生成一排方块（W10 D2：目前只打日志）")),
		FSlateIcon(),
		FUIAction(FExecuteAction::CreateRaw(this, &FHelloEditorModule::OnPlaceBlocksClicked)));

	UE_LOG(LogHelloEditor, Warning, TEXT("[HelloEditor] 已注册菜单项：工具 → HelloUE → 批量放方块"));
}

void FHelloEditorModule::OnPlaceBlocksClicked()
{
	// D2 先证明"菜单项真的有响应"
	UE_LOG(LogHelloEditor, Warning, TEXT("[HelloEditor] 菜单项被点击了：批量放方块（D3 会实现真正的生成）"));
}

IMPLEMENT_MODULE(FHelloEditorModule, HelloEditor)
