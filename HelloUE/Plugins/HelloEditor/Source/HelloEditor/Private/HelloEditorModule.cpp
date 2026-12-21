#define LOCTEXT_NAMESPACE "HelloEditorModule"

#include "HelloEditorModule.h"

#include "Components/StaticMeshComponent.h"
#include "Editor.h"
#include "Engine/Level.h"
#include "Engine/Selection.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/World.h"
#include "Modules/ModuleManager.h"
#include "ScopedTransaction.h"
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
		FText::FromString(TEXT("在每个选中物体旁边生成一排方块（W10 D3）")),
		FSlateIcon(),
		FUIAction(FExecuteAction::CreateRaw(this, &FHelloEditorModule::OnPlaceBlocksClicked)));

	UE_LOG(LogHelloEditor, Warning, TEXT("[HelloEditor] 已注册菜单项：工具 → HelloUE → 批量放方块"));
}

void FHelloEditorModule::OnPlaceBlocksClicked()
{
	// ① 拿到"编辑器世界" —— 注意不是游戏世界（PIE 里那个）
	UWorld* World = GEditor ? GEditor->GetEditorWorldContext().World() : nullptr;
	if (World == nullptr)
	{
		UE_LOG(LogHelloEditor, Warning, TEXT("[HelloEditor] 拿不到编辑器世界"));
		return;
	}

	// ② 选中的 Actor（编辑器选的，不是游戏里的"选中"）
	TArray<AActor*> SelectedActors;
	GEditor->GetSelectedActors()->GetSelectedObjects<AActor>(SelectedActors);
	if (SelectedActors.Num() == 0)
	{
		UE_LOG(LogHelloEditor, Warning, TEXT("[HelloEditor] 先在视口里选中至少一个 Actor"));
		return;
	}

	UStaticMesh* CubeMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMesh == nullptr)
	{
		UE_LOG(LogHelloEditor, Warning, TEXT("[HelloEditor] 找不到 /Engine/BasicShapes/Cube"));
		return;
	}

	// ③ 事务：让这次操作可以被 Ctrl+Z 撤销
	const FScopedTransaction Transaction(LOCTEXT("HelloUE_PlaceBlocks", "批量放方块"));

	// 先打一行日志：到底选了谁。这样"没选中"和"选中了 1 个"一眼能分清。
	FString SelectedNames;
	for (AActor* SelectedForLog : SelectedActors)
	{
		if (SelectedForLog)
		{
			SelectedNames += SelectedForLog->GetActorLabel() + TEXT(" ");
		}
	}
	UE_LOG(LogHelloEditor, Warning, TEXT("[HelloEditor] 当前选中 %d 个：%s"),
		SelectedActors.Num(), *SelectedNames);

	ULevel* Level = World->GetCurrentLevel();
	int32 Placed = 0;

	for (AActor* Selected : SelectedActors)
	{
		if (Selected == nullptr)
		{
			continue;
		}

		const FVector Base = Selected->GetActorLocation();
		for (int32 i = 0; i < 5; ++i)
		{
			const FVector Location = Base + FVector(0.f, 150.f * (i + 1), 0.f);
			const FTransform Transform(FRotator::ZeroRotator, Location);

			// 用编辑器的 AddActor（而不是 World->SpawnActor），它会自动处理关卡归属。
			// 最后一个参数 bSelectActor=false：**别改选中集**。
			// 默认是 true —— 那样每次生成都会把新方块选中，
			// 于是下次再点菜单时"选中数"永远是 1，看起来像"没选也生成了"。
			AStaticMeshActor* Block = Cast<AStaticMeshActor>(
				GEditor->AddActor(Level, AStaticMeshActor::StaticClass(), Transform,
					/*bSilent=*/false, /*ObjectFlags=*/RF_Transactional, /*bSelectActor=*/false));

			if (Block == nullptr)
			{
				continue;
			}

			++Placed;
			Block->SetActorLabel(FString::Printf(TEXT("HelloBlock_%d"), Placed));
			if (UStaticMeshComponent* MeshComp = Block->GetStaticMeshComponent())
			{
				MeshComp->SetStaticMesh(CubeMesh);
			}
		}
	}

	// ④ 告诉编辑器"世界被改过了"（标题栏会出现 * 号，保存时会写入关卡）
	World->MarkPackageDirty();
	GEditor->NoteSelectionChange();

	UE_LOG(LogHelloEditor, Warning, TEXT("[HelloEditor] 批量放方块完成：为 %d 个选中物体生成了 %d 个方块"),
		SelectedActors.Num(), Placed);
}

IMPLEMENT_MODULE(FHelloEditorModule, HelloEditor)

#undef LOCTEXT_NAMESPACE
