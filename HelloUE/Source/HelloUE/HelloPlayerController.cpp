#include "HelloPlayerController.h"

#include "Camera/PlayerCameraManager.h"
#include "EngineUtils.h"
#include "GameFramework/Pawn.h"
#include "SpinningCube.h"
#include "HelloUE.h"

AHelloPlayerController::AHelloPlayerController()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AHelloPlayerController::BeginPlay()
{
	Super::BeginPlay();

	APawn* MyPawn = GetPawn();
	UE_LOG(LogHelloUE, Warning, TEXT("[PC] BeginPlay：我控制着 %s；相机管理器 %s"),
		MyPawn ? *MyPawn->GetName() : TEXT("None"),
		PlayerCameraManager ? TEXT("已创建") : TEXT("无"));

	// 在世界里找一个 ASpinningCube 当"另一个观察目标"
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
	else
	{
		UE_LOG(LogHelloUE, Warning, TEXT("[PC] 关卡里没有 ASpinningCube，跳过视角切换实验"));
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
