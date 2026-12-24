#include "HelloPlayerController.h"

#include "Blueprint/UserWidget.h"
#include "Camera/PlayerCameraManager.h"
#include "CollisionLab.h"
#include "CollisionQueryParams.h"
#include "ComponentLab.h"
#include "Components/InputComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/HitResult.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "EngineUtils.h"
#include "DrawDebugHelpers.h"
#include "GameFramework/Pawn.h"
#include "InputCoreTypes.h"
#include "HelloCharacter.h"
#include "HelloGameState.h"
#include "HelloHUDWidget.h"
#include "HelloPlayerState.h"
#include "InteractBox.h"
#include "Interactable.h"
#include "LifecycleLab.h"
#include "SoftRefLab.h"
#include "SpinningCube.h"
#include "HelloUE.h"

AHelloPlayerController::AHelloPlayerController()
{
	// ⚠️ 必须保持 true：引擎的输入处理链挂在 PlayerController 的 Tick 上
	// TickActor -> PlayerTick -> TickPlayerInput -> ProcessPlayerInput -> 分发给输入组件
	// 关掉它会让所有按键绑定静默失效（按键仍会进 InputKey，但永远到不了组件）
	PrimaryActorTick.bCanEverTick = true;

	// W8 D1：HUD 控件类，约定放在 /Game/UI/WBP_HUD
	// （和输入资产一样，新建蓝图后需要重启编辑器才会被找到）
	static ConstructorHelpers::FClassFinder<UUserWidget> HUDClassFinder(TEXT("/Game/UI/WBP_HUD"));
	if (HUDClassFinder.Succeeded())
	{
		HUDWidgetClass = HUDClassFinder.Class;
	}
}

void AHelloPlayerController::BeginPlay()
{
	Super::BeginPlay();

	APawn* MyPawn = GetPawn();
	UE_LOG(LogHelloUE, Warning, TEXT("[PC] BeginPlay：控制着 %s；相机管理器 %s"),
		MyPawn ? *MyPawn->GetName() : TEXT("None"),
		PlayerCameraManager ? TEXT("已创建") : TEXT("无"));

	// 关卡里如果有 SpinningCube，就做一次"切换观察目标"的演示
	for (TActorIterator<ASpinningCube> It(GetWorld()); It; ++It)
	{
		OtherTarget = *It;
		break;
	}

	if (OtherTarget.IsValid())
	{
		UE_LOG(LogHelloUE, Warning, TEXT("[PC] 找到观察目标 %s，3 秒后切换视角"), *OtherTarget->GetName());
		GetWorldTimerManager().SetTimer(SwitchTimerA, this, &AHelloPlayerController::SwitchViewToTarget, 3.f, false);
	}

	// ---- W8 D1：把 HUD 加到屏幕上 ----
	if (HUDWidgetClass == nullptr)
	{
		UE_LOG(LogHelloUE, Warning, TEXT("[UI] 没有找到 HUD 控件类（/Game/UI/WBP_HUD），本局没有 HUD"));
		return;
	}

	HUDWidget = CreateWidget<UUserWidget>(this, HUDWidgetClass);
	if (HUDWidget)
	{
		HUDWidget->AddToViewport();
		UE_LOG(LogHelloUE, Warning, TEXT("[UI] HUD 已添加到视口：%s"), *HUDWidgetClass->GetName());
	}

	// ---- W8 D3：把 HUD 接到真实数据（事件驱动，不轮询）----
	AHelloPlayerState* PS = GetPlayerState<AHelloPlayerState>();
	AHelloGameState* GS = GetWorld() ? GetWorld()->GetGameState<AHelloGameState>() : nullptr;

	if (PS)
	{
		PS->OnCollectedScoreChanged.AddDynamic(this, &AHelloPlayerController::HandleCollectedScoreChanged);
	}
	else
	{
		UE_LOG(LogHelloUE, Warning, TEXT("[UI] 拿不到 PlayerState，分数不会更新"));
	}

	if (GS)
	{
		GS->OnCollectionChanged.AddDynamic(this, &AHelloPlayerController::HandleCollectionChanged);
		// W11 D1：比赛结束 → 显示"按 R 重新开始"
		GS->OnMatchEnded.AddDynamic(this, &AHelloPlayerController::HandleMatchEndedForPrompt);
	}
	else
	{
		UE_LOG(LogHelloUE, Warning, TEXT("[UI] 拿不到 GameState，收集进度不会更新"));
	}

	// 先把当前值刷进去（HUD 刚建出来时是 0/0）
	if (UHelloHUDWidget* HelloHUD = Cast<UHelloHUDWidget>(HUDWidget))
	{
		HelloHUD->SetScoreText(PS ? PS->CollectedScore : 0);
		HelloHUD->SetProgressText(GS ? GS->CollectedCount : 0, GS ? GS->CollectionTarget : 0);
	}
	else if (HUDWidget)
	{
		UE_LOG(LogHelloUE, Warning, TEXT("[UI] HUD 的父类不是 UHelloHUDWidget，无法用 C++ 访问控件"));
	}
}

void AHelloPlayerController::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	// 解开绑定：PlayerState / GameState 可能比 HUD 活得久
	if (AHelloPlayerState* PS = GetPlayerState<AHelloPlayerState>())
	{
		PS->OnCollectedScoreChanged.RemoveDynamic(this, &AHelloPlayerController::HandleCollectedScoreChanged);
	}

	if (AHelloGameState* GS = GetWorld() ? GetWorld()->GetGameState<AHelloGameState>() : nullptr)
	{
		GS->OnCollectionChanged.RemoveDynamic(this, &AHelloPlayerController::HandleCollectionChanged);
		GS->OnMatchEnded.RemoveDynamic(this, &AHelloPlayerController::HandleMatchEndedForPrompt);
	}

	Super::EndPlay(EndPlayReason);
}

void AHelloPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	// W11 D1：不用 Enhanced Input 资产，直接绑一个原始按键（BindKey）。
	// 适合"调试 / 重开"这种一次性按键；带修饰键、长按、手柄映射的正式输入还是用 IA + IMC。
	if (InputComponent)
	{
		InputComponent->BindKey(EKeys::R, IE_Pressed, this, &AHelloPlayerController::OnRestartPressed);
		UE_LOG(LogHelloUE, Warning, TEXT("[Input] 已绑定 R 键（比赛结束后重新开始）"));
	}
}

void AHelloPlayerController::HandleMatchEndedForPrompt()
{
	const AHelloGameState* GS = GetWorld() ? GetWorld()->GetGameState<AHelloGameState>() : nullptr;
	const bool bWin = GS && GS->WasClearedByCollection();

	if (AHelloCharacter* MyCharacter = Cast<AHelloCharacter>(GetPawn()))
	{
		// 用临时提示覆盖很久（直到重新开始），因为比赛已经结束、准星提示不会再出现
		MyCharacter->ShowTransientPrompt(bWin ? TEXT("通关！按 R 重新开始") : TEXT("时间到！按 R 重新开始"), 3600.f);
	}
}

void AHelloPlayerController::OnRestartPressed()
{
	const AHelloGameState* GS = GetWorld() ? GetWorld()->GetGameState<AHelloGameState>() : nullptr;
	if (GS && !GS->IsMatchOver())
	{
		UE_LOG(LogHelloUE, Warning, TEXT("[Restart] 比赛还没结束，按 R 无效"));
		return;
	}

	const FString LevelName = UGameplayStatics::GetCurrentLevelName(this, true);
	UE_LOG(LogHelloUE, Warning, TEXT("[Restart] 重新开始：重载关卡 %s"), *LevelName);

	// 最简单、最可靠的"重开"：重载当前关卡。
	// 所有状态（GameState / PlayerState / 场景里的道具）都回到初始状态。
	UGameplayStatics::OpenLevel(this, FName(*LevelName));
}

void AHelloPlayerController::HandleCollectedScoreChanged(int32 NewScore, int32 Delta)
{
	UE_LOG(LogHelloUE, Warning, TEXT("[UI] 收到分数变化：%d（本次 +%d）"), NewScore, Delta);

	if (UHelloHUDWidget* HelloHUD = Cast<UHelloHUDWidget>(HUDWidget))
	{
		HelloHUD->SetScoreText(NewScore);
	}
}

void AHelloPlayerController::HandleCollectionChanged(int32 NewCount, int32 Target)
{
	UE_LOG(LogHelloUE, Warning, TEXT("[UI] 收到收集进度：%d / %d"), NewCount, Target);

	if (UHelloHUDWidget* HelloHUD = Cast<UHelloHUDWidget>(HUDWidget))
	{
		HelloHUD->SetProgressText(NewCount, Target);
	}
}

void AHelloPlayerController::SwitchViewToTarget()
{
	if (!OtherTarget.IsValid())
	{
		return;
	}

	UE_LOG(LogHelloUE, Warning, TEXT("[PC] 切换 ViewTarget -> %s"), *OtherTarget->GetName());
	SetViewTargetWithBlend(OtherTarget.Get(), 1.f, VTBlend_Cubic);

	GetWorldTimerManager().SetTimer(SwitchTimerB, this, &AHelloPlayerController::SwitchViewBack, 3.f, false);
}

void AHelloPlayerController::SwitchViewBack()
{
	APawn* MyPawn = GetPawn();
	UE_LOG(LogHelloUE, Warning, TEXT("[PC] 切回自己的 Pawn：%s"), MyPawn ? *MyPawn->GetName() : TEXT("None"));
	SetViewTargetWithBlend(MyPawn, 1.f, VTBlend_Cubic);
}

void AHelloPlayerController::TraceForward()
{
	// 1. 起点：摄像机（不是角色！角色眼睛可能在胶囊中心，视野对不上）
	FVector ViewLocation;
	FRotator ViewRotation;
	GetPlayerViewPoint(ViewLocation, ViewRotation);

	const FVector Start = ViewLocation;
	const FVector End = Start + ViewRotation.Vector() * 1000.f;

	// 2. 查询参数：第三个参数把自己的 Pawn 排除掉，
	//    否则射线会从胶囊内部起步，立刻命中自己
	FCollisionQueryParams Params(TEXT("TraceForward"), /*bTraceComplex=*/false, GetPawn());

	// 3. 打一条单线：只关心第一个阻挡物，通道用 ECC_Visibility
	FHitResult Hit;
	const bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params);

	// 4. 可视化：打中画绿线到命中点，没打中画满全程的红线
	DrawDebugLine(GetWorld(), Start, bHit ? Hit.ImpactPoint : End,
		bHit ? FColor::Green : FColor::Red, /*bPersistent=*/false, 2.f, 0, 2.f);

	if (bHit)
	{
		UE_LOG(LogHelloUE, Warning, TEXT("[Trace] 命中 %s（组件 %s），距离 %.0f cm，通道 Visibility"),
			Hit.GetActor() ? *Hit.GetActor()->GetName() : TEXT("?"),
			Hit.GetComponent() ? *Hit.GetComponent()->GetName() : TEXT("?"),
			Hit.Distance);

		// 运行时类型检查：只有真的是碰撞实验方块，才去读它的 Label
		if (ACollisionLab* Lab = Cast<ACollisionLab>(Hit.GetActor()))
		{
			UE_LOG(LogHelloUE, Warning, TEXT("[Trace] 这是一个碰撞实验方块，Label = %s"), *Lab->Label);
		}
	}
	else
	{
		UE_LOG(LogHelloUE, Warning, TEXT("[Trace] 1000cm 内什么都没打到"));
	}
}

void AHelloPlayerController::Interact()
{
	// 真正的交互逻辑已经搬到 AHelloCharacter::DoInteract()。
	// 这里只保留一个"调试后门"：控制台命令转发给当前 Pawn。
	if (AHelloCharacter* MyCharacter = Cast<AHelloCharacter>(GetPawn()))
	{
		MyCharacter->DoInteract();
	}
	else
	{
		UE_LOG(LogHelloUE, Warning, TEXT("[Interact] 当前 Pawn 不是 AHelloCharacter，无法交互"));
	}
}

void AHelloPlayerController::InteractDistance(float Distance)
{
	// Exec 函数可以带参数：控制台里写 InteractDistance 3000，
	// UHT 生成的胶水代码会替我们把 "3000" 解析成 float。
	if (AHelloCharacter* MyCharacter = Cast<AHelloCharacter>(GetPawn()))
	{
		MyCharacter->DoInteractWithDistance(Distance);
	}
	else
	{
		UE_LOG(LogHelloUE, Warning, TEXT("[InteractDistance] 当前 Pawn 不是 AHelloCharacter"));
	}
}

void AHelloPlayerController::DumpInteractables()
{
	const FVector PawnLoc = GetPawn() ? GetPawn()->GetActorLocation() : FVector::ZeroVector;
	int32 Count = 0;

	for (TActorIterator<AInteractBox> It(GetWorld()); It; ++It)
	{
		AInteractBox* Box = *It;
		++Count;

		const ECollisionResponse Resp = Box->Mesh
			? Box->Mesh->GetCollisionResponseToChannel(ECC_GameTraceChannel1)
			: ECR_MAX;

		UE_LOG(LogHelloUE, Warning,
			TEXT("[Dump] #%d %s | Label=%s | 位置=%s | 距角色 %.0f cm | 碰撞Enabled=%d | Interact通道响应=%d(2=Block) | Profile=%s"),
			Count, *Box->GetName(), *Box->Label,
			*Box->GetActorLocation().ToCompactString(),
			FVector::Dist(Box->GetActorLocation(), PawnLoc),
			Box->Mesh ? static_cast<int32>(Box->Mesh->GetCollisionEnabled()) : -1,
			static_cast<int32>(Resp),
			Box->Mesh ? *Box->Mesh->GetCollisionProfileName().ToString() : TEXT("无Mesh"));
	}

	UE_LOG(LogHelloUE, Warning, TEXT("[Dump] 关卡里共有 %d 个 AInteractBox"), Count);
}

void AHelloPlayerController::SpawnLifecycle()
{
	if (!GetWorld())
	{
		return;
	}

	// 生成在角色前方 300cm、高一点的位置，方便看见
	FVector TargetLocation = FVector::ZeroVector;
	if (APawn* MyPawn = GetPawn())
	{
		TargetLocation = MyPawn->GetActorLocation() + MyPawn->GetActorForwardVector() * 300.f + FVector(0.f, 0.f, 80.f);
	}

	FActorSpawnParameters Params;
	// 目标位置可能和别的物体重叠，强制生成，不要因为"生成位置被占"而失败
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	ALifecycleLab* Spawned = GetWorld()->SpawnActor<ALifecycleLab>(
		ALifecycleLab::StaticClass(), TargetLocation, FRotator::ZeroRotator, Params);

	UE_LOG(LogHelloUE, Warning, TEXT("[Life] SpawnActor 返回：%s"),
		Spawned ? *Spawned->GetName() : TEXT("nullptr（生成失败）"));
}

void AHelloPlayerController::KillLifecycle()
{
	int32 Count = 0;
	for (TActorIterator<ALifecycleLab> It(GetWorld()); It; ++It)
	{
		ALifecycleLab* Lab = *It;
		UE_LOG(LogHelloUE, Warning, TEXT("[Life] 准备销毁 %s"), *Lab->GetName());
		Lab->Destroy();
		++Count;
	}

	UE_LOG(LogHelloUE, Warning, TEXT("[Life] 共销毁 %d 个样本"), Count);
}
void AHelloPlayerController::AddRuntimeComponent()
{
	int32 Found = 0;
	for (TActorIterator<AComponentLab> It(GetWorld()); It; ++It)
	{
		It->AddRuntimeMesh();
		++Found;
	}

	if (Found == 0)
	{
		UE_LOG(LogHelloUE, Warning, TEXT("[Comp] 关卡里没有 AComponentLab，先从 Place Actors 拖一个进来"));
	}
	else
	{
		UE_LOG(LogHelloUE, Warning, TEXT("[Comp] 已为 %d 个 AComponentLab 添加组件"), Found);
	}
}
void AHelloPlayerController::LoadSoftMesh()
{
	for (TActorIterator<ASoftRefLab> It(GetWorld()); It; ++It)
	{
		It->LoadSoftNow();
		return;
	}

	UE_LOG(LogHelloUE, Warning, TEXT("[SoftRef] 关卡里没有 ASoftRefLab，先从「放置 Actor」面板拖一个进来"));
}
void AHelloPlayerController::LoadSoftMeshAsync()
{
	for (TActorIterator<ASoftRefLab> It(GetWorld()); It; ++It)
	{
		It->LoadSoftAsync();
		return;
	}

	UE_LOG(LogHelloUE, Warning, TEXT("[SoftRef] 关卡里没有 ASoftRefLab"));
}
void AHelloPlayerController::SimulateWork(float MsPerFrame)
{
	SimulatedWorkMs = FMath::Clamp(MsPerFrame, 0.f, 200.f);
	UE_LOG(LogHelloUE, Warning, TEXT("[Perf] 游戏线程每帧人为负载：%.1f ms（0 表示关闭）"), SimulatedWorkMs);
}

void AHelloPlayerController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (SimulatedWorkMs <= 0.f)
	{
		return;
	}

	// 故意在游戏线程上空转，模拟一段耗时逻辑
	const double EndTime = FPlatformTime::Seconds() + SimulatedWorkMs / 1000.0;
	while (FPlatformTime::Seconds() < EndTime)
	{
		// busy wait
	}
}