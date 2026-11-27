#include "HelloPlayerController.h"

#include "Camera/PlayerCameraManager.h"
#include "EngineUtils.h"
#include "GameFramework/Pawn.h"
#include "SpinningCube.h"
#include "HelloUE.h"

AHelloPlayerController::AHelloPlayerController()
{
	// ⚠️ 必须保持 true：引擎的输入处理链挂在 PlayerController 的 Tick 上
	// TickActor -> PlayerTick -> TickPlayerInput -> ProcessPlayerInput -> 分发给输入组件
	// 关掉它会让所有按键绑定静默失效（按键仍会进 InputKey，但永远到不了组件）
	PrimaryActorTick.bCanEverTick = true;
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
