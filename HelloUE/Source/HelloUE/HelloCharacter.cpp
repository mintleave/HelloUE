#include "HelloCharacter.h"

#include "Camera/CameraComponent.h"
#include "CollisionQueryParams.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "Engine/HitResult.h"
#include "Engine/LocalPlayer.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/SpringArmComponent.h"
#include "HelloGameState.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "InteractComponent.h"
#include "Interactable.h"
#include "Slate/SInteractPrompt.h"
#include "UObject/ConstructorHelpers.h"
#include "HelloUE.h"

AHelloCharacter::AHelloCharacter()
{
	// 不让角色跟着控制器朝向转，改用"朝移动方向转"
	bUseControllerRotationYaw = false;

	UCharacterMovementComponent* Movement = GetCharacterMovement();
	Movement->bOrientRotationToMovement = true;
	Movement->RotationRate = FRotator(0.f, 540.f, 0.f);
	Movement->JumpZVelocity = 600.f;
	Movement->AirControl = 0.35f;

	// 相机吊臂挂在胶囊上
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.f;
	CameraBoom->bUsePawnControlRotation = true;
	CameraBoom->SetRelativeLocation(FVector(0.f, 0.f, 60.f));

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	// 临时外观
	Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
	Body->SetupAttachment(RootComponent);
	Body->SetCollisionProfileName(TEXT("NoCollision"));
	Body->SetRelativeLocation(FVector(0.f, 0.f, -30.f));
	Body->SetRelativeScale3D(FVector(0.8f, 0.8f, 1.4f));

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMesh.Succeeded())
	{
		Body->SetStaticMesh(CubeMesh.Object);
	}

	// 输入资产：约定放在 /Game/Input/ 下
	static ConstructorHelpers::FObjectFinder<UInputMappingContext> IMC(TEXT("/Game/Input/IMC_Default"));
	if (IMC.Succeeded())
	{
		DefaultMappingContext = IMC.Object;
	}

	static ConstructorHelpers::FObjectFinder<UInputAction> MoveIA(TEXT("/Game/Input/IA_Move"));
	if (MoveIA.Succeeded())
	{
		MoveAction = MoveIA.Object;
	}

	static ConstructorHelpers::FObjectFinder<UInputAction> LookIA(TEXT("/Game/Input/IA_Look"));
	if (LookIA.Succeeded())
	{
		LookAction = LookIA.Object;
	}

	static ConstructorHelpers::FObjectFinder<UInputAction> InteractIA(TEXT("/Game/Input/IA_Interact"));
	if (InteractIA.Succeeded())
	{
		InteractAction = InteractIA.Object;
	}
	else
	{
		UE_LOG(LogHelloUE, Warning, TEXT("[Character] 没找到 /Game/Input/IA_Interact（新建资产后需要重启编辑器）"));
	}
}

void AHelloCharacter::BeginPlay()
{
	Super::BeginPlay();

	// 把映射上下文注册到本地玩家
	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
				ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			if (DefaultMappingContext)
			{
				Subsystem->AddMappingContext(DefaultMappingContext, 0);
			}
			else
			{
				UE_LOG(LogHelloUE, Error, TEXT("[Character] 缺少输入映射上下文，检查 /Game/Input/IMC_Default"));
			}
		}
	}

	UE_LOG(LogHelloUE, Warning, TEXT("[Character] %s BeginPlay，位置 %s"),
		*GetName(), *GetActorLocation().ToString());

	// ---- W8 D4：创建 Slate 提示控件，挂到视口 ----
	if (GEngine && GEngine->GameViewport)
	{
		InteractPrompt = SNew(SInteractPrompt);
		GEngine->GameViewport->AddViewportWidgetContent(InteractPrompt.ToSharedRef(), 10);
		UE_LOG(LogHelloUE, Warning, TEXT("[UI] Slate 提示控件已挂到视口"));
	}
}

void AHelloCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	// W11 D2 修复：把 Slate 提示控件从视口摘掉。
	// AddViewportWidgetContent 让 GameViewport 持有一份引用 —— 角色销毁了它也不会自动消失，
	// 于是重载关卡后旧的"时间到！按 R 重新开始"还留在屏幕上（而且每重开一次就多一份）。
	if (InteractPrompt.IsValid() && GEngine && GEngine->GameViewport)
	{
		GEngine->GameViewport->RemoveViewportWidgetContent(InteractPrompt.ToSharedRef());
	}
	InteractPrompt.Reset();

	Super::EndPlay(EndPlayReason);
}

void AHelloCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	UE_LOG(LogHelloUE, Warning, TEXT("[Character] %s 被控制器接管：%s"),
		*GetName(), NewController ? *NewController->GetName() : TEXT("None"));
}

void AHelloCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (EIC == nullptr)
	{
		UE_LOG(LogHelloUE, Error, TEXT("[Character] InputComponent 不是 EnhancedInputComponent"));
		return;
	}

	if (MoveAction)
	{
		EIC->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AHelloCharacter::MoveInput);
	}

	if (LookAction)
	{
		EIC->BindAction(LookAction, ETriggerEvent::Triggered, this, &AHelloCharacter::LookInput);
	}

	if (InteractAction)
	{
		// 注意这里用的是 Started，不是 Triggered：
		// Triggered 在按住的每一帧都会触发（移动要用这个），
		// Started 只在"按下的那一瞬间"触发一次（交互要用这个）。
		EIC->BindAction(InteractAction, ETriggerEvent::Started, this, &AHelloCharacter::DoInteract);
	}
}

void AHelloCharacter::MoveInput(const FInputActionValue& Value)
{
	const FVector2D Axis = Value.Get<FVector2D>();

	// X = 前后，Y = 左右（在 IMC 里用 Modifier 把 WASD 映射成这个形状）
	AddMovementInput(GetActorForwardVector(), Axis.X);
	AddMovementInput(GetActorRightVector(), Axis.Y);
}

void AHelloCharacter::LookInput(const FInputActionValue& Value)
{
	const FVector2D Axis = Value.Get<FVector2D>();

	AddControllerYawInput(Axis.X);
	AddControllerPitchInput(Axis.Y);
}

void AHelloCharacter::DoInteract()
{
	DoInteractWithDistance(InteractDistance);
}

void AHelloCharacter::DoInteractWithDistance(float Distance)
{
	// 比赛结束了就别再捡东西（规则由 GameState 掌握，角色只问一句）
	if (const AHelloGameState* GS = GetWorld() ? GetWorld()->GetGameState<AHelloGameState>() : nullptr)
	{
		if (GS->IsMatchOver())
		{
			UE_LOG(LogHelloUE, Verbose, TEXT("[Interact] 比赛已结束，交互关闭"));
			return;
		}
	}

	// 起点用"眼睛"的视角：有控制器时就是相机（第三人称下在身后 400cm），
	// 没控制器（比如被 AI 控制或还没被 Possess）就退回角色自己的位置/朝向。
	FVector ViewLocation = GetActorLocation();
	FRotator ViewRotation = GetActorRotation();
	if (AController* MyController = GetController())
	{
		MyController->GetPlayerViewPoint(ViewLocation, ViewRotation);
	}

	const float ClampedDistance = FMath::Clamp(Distance, 10.f, 100000.f);

	const FVector Start = ViewLocation;
	const FVector End = Start + ViewRotation.Vector() * ClampedDistance;

	// 把自己排除掉，否则射线从自己身上起步
	FCollisionQueryParams Params(TEXT("Interact"), /*bTraceComplex=*/false, this);

	FHitResult Hit;
	const bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_GameTraceChannel1, Params);

	DrawDebugLine(GetWorld(), Start, bHit ? Hit.ImpactPoint : End,
		bHit ? FColor::Yellow : FColor::Red, false, 1.5f, 0, 2.f);

	if (!bHit || !Hit.GetActor())
	{
		UE_LOG(LogHelloUE, Verbose, TEXT("[Interact] %.0f cm 内没有可交互物"), ClampedDistance);
		return;
	}

	AActor* HitActor = Hit.GetActor();

	// ① 组件路径（推荐）：能力挂在组件上——扫一遍这个 Actor 身上的组件，
	//    谁实现了 IInteractable 就交给谁。这样任何 Actor 挂上组件都能交互，
	//    不需要为它写一行 C++。
	TArray<UActorComponent*> Components;
	HitActor->GetComponents(Components);
	for (UActorComponent* Comp : Components)
	{
		if (Comp && Comp->Implements<UInteractable>())
		{
			IInteractable::Execute_OnInteract(Comp, this);
			return;
		}
	}

	// ② Actor 路径（旧写法）：能力直接写在 Actor 自己身上
	if (HitActor->Implements<UInteractable>())
	{
		IInteractable::Execute_OnInteract(HitActor, this);
		return;
	}

	UE_LOG(LogHelloUE, Warning, TEXT("[Interact] 打中了 %s，但它没有可交互的东西"), *HitActor->GetName());
}

void AHelloCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	// 节流：0.1 秒查一次就够，没必要每帧打射线
	FocusAccumulator += DeltaSeconds;
	if (FocusAccumulator < FocusCheckInterval)
	{
		return;
	}
	FocusAccumulator = 0.f;

	// 比赛结束后不再提示：交互已经关了，再显示"准星对准：门"只会误导玩家
	if (!AHelloGameState::IsInteractionAllowed(this))
	{
		FocusedActor = nullptr;
		return;
	}

	FVector ViewLocation = GetActorLocation();
	FRotator ViewRotation = GetActorRotation();
	if (AController* MyController = GetController())
	{
		MyController->GetPlayerViewPoint(ViewLocation, ViewRotation);
	}

	const FVector End = ViewLocation + ViewRotation.Vector() * InteractDistance;
	FCollisionQueryParams Params(TEXT("FocusCheck"), false, this);

	FHitResult Hit;
	AActor* NewFocus = nullptr;
	if (GetWorld()->LineTraceSingleByChannel(Hit, ViewLocation, End, ECC_GameTraceChannel1, Params))
	{
		NewFocus = Hit.GetActor();
	}

	// 只在"换目标"的那一帧打日志，避免刷屏
	if (NewFocus != FocusedActor.Get())
	{
		FocusedActor = NewFocus;
		if (NewFocus)
		{
			UE_LOG(LogHelloUE, Warning, TEXT("[Focus] 准星对准：%s"), *GetInteractLabel(NewFocus));
		}
		else
		{
			UE_LOG(LogHelloUE, Verbose, TEXT("[Focus] 准星移开了"));
		}
	}

	// 临时提示：在物体上方画一行字（W8 D4 起改用 Slate 控件，见下方 UpdatePrompt）
	if (bShowFocusDebug && FocusedActor.IsValid())
	{
		DrawDebugString(GetWorld(), FocusedActor->GetActorLocation() + FVector(0.f, 0.f, 70.f),
			GetInteractLabel(FocusedActor.Get()), nullptr, FColor::Yellow, 0.15f, true, 1.2f);
	}

	UpdatePrompt();
}

void AHelloCharacter::UpdatePrompt()
{
	if (!InteractPrompt.IsValid())
	{
		return;
	}

	// W9 D5：临时提示优先（加载中… / 加载完成）
	const float Now = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.f;
	if (!TransientPromptText.IsEmpty())
	{
		if (Now < TransientPromptEndTime)
		{
			InteractPrompt->SetPrompt(FText::FromString(TransientPromptText));
			return;
		}

		TransientPromptText.Reset();
	}

	if (FocusedActor.IsValid())
	{
		InteractPrompt->SetPrompt(FText::FromString(
			FString::Printf(TEXT("按 E 拾取 %s"), *GetInteractLabel(FocusedActor.Get()))));
	}
	else
	{
		InteractPrompt->SetPrompt(FText::GetEmpty());
	}
}

void AHelloCharacter::ShowTransientPrompt(const FString& Text, float Duration)
{
	TransientPromptText = Text;
	TransientPromptEndTime = (GetWorld() ? GetWorld()->GetTimeSeconds() : 0.f) + FMath::Max(Duration, 0.1f);
	UpdatePrompt();
}

FString AHelloCharacter::GetInteractLabel(AActor* Actor) const
{
	if (!Actor)
	{
		return FString();
	}

	TArray<UActorComponent*> Components;
	Actor->GetComponents(Components);
	for (UActorComponent* Comp : Components)
	{
		if (Comp && Comp->Implements<UInteractable>())
		{
			if (const UInteractComponent* InteractComp = Cast<UInteractComponent>(Comp))
			{
				return InteractComp->Label;
			}
			return Comp->GetClass()->GetName();
		}
	}

	return Actor->GetName();
}