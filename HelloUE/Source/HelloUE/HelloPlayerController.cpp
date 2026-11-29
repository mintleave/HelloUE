#include "HelloPlayerController.h"

#include "Camera/PlayerCameraManager.h"
#include "CollisionLab.h"
#include "CollisionQueryParams.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/HitResult.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "DrawDebugHelpers.h"
#include "GameFramework/Pawn.h"
#include "InteractBox.h"
#include "Interactable.h"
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
	FVector ViewLocation;
	FRotator ViewRotation;
	GetPlayerViewPoint(ViewLocation, ViewRotation);

	const FVector Start = ViewLocation;
	const FVector End = Start + ViewRotation.Vector() * 800.f;

	FCollisionQueryParams Params(TEXT("Interact"), /*bTraceComplex=*/false, GetPawn());

	// 注意通道：不是 Visibility，是我们自己定义的 Interact 通道
	FHitResult Hit;
	const bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_GameTraceChannel1, Params);

	DrawDebugLine(GetWorld(), Start, bHit ? Hit.ImpactPoint : End,
		bHit ? FColor::Yellow : FColor::Red, false, 2.f, 0, 3.f);

	UE_LOG(LogHelloUE, Warning, TEXT("[Interact] 起点 %s → 终点 %s，命中=%s"),
		*Start.ToCompactString(), *End.ToCompactString(), bHit ? TEXT("是") : TEXT("否"));

	if (!bHit || !Hit.GetActor())
	{
		// 交叉验证一：同一条线改用 Visibility 通道，看沿路到底有什么
		FHitResult VisHit;
		if (GetWorld()->LineTraceSingleByChannel(VisHit, Start, End, ECC_Visibility, Params))
		{
			UE_LOG(LogHelloUE, Warning, TEXT("[Interact] 但 Visibility 通道命中了 %s（距离 %.0f cm）—— 说明路上的东西没对 Interact 通道响应"),
				*VisHit.GetActor()->GetName(), VisHit.Distance);
		}
		else
		{
			UE_LOG(LogHelloUE, Warning, TEXT("[Interact] Visibility 通道同样一无所获 —— 你面前根本没东西（或者超出 800cm）"));
		}

		// 交叉验证二：把世界里所有 AInteractBox 都点一遍名
		DumpInteractables();
		return;
	}

	AActor* HitActor = Hit.GetActor();

	// 接口检查：这个物体有没有实现 IInteractable？
	if (HitActor->Implements<UInteractable>())
	{
		// 接口方法要用 Execute_ 前缀调用（它内部会去找 _Implementation）
		IInteractable::Execute_OnInteract(HitActor, GetPawn());
	}
	else
	{
		UE_LOG(LogHelloUE, Warning, TEXT("[Interact] 打中了 %s，但它没有实现 IInteractable"), *HitActor->GetName());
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
