#include "HelloCharacter.h"

#include "Camera/CameraComponent.h"
#include "CollisionQueryParams.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/HitResult.h"
#include "Engine/LocalPlayer.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "Interactable.h"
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
