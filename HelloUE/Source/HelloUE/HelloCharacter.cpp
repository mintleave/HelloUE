#include "HelloCharacter.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/LocalPlayer.h"
#include "Engine/StaticMesh.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputAction.h"
#include "InputMappingContext.h"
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
				UE_LOG(LogHelloUE, Warning, TEXT("[Character] 已添加输入映射上下文"));
			}
			else
			{
				UE_LOG(LogHelloUE, Error, TEXT("[Character] 没有输入映射上下文，检查 /Game/Input/IMC_Default"));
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

	UE_LOG(LogHelloUE, Warning, TEXT("[Character] 输入绑定完成：Move=%s Look=%s"),
		MoveAction ? TEXT("ok") : TEXT("missing"),
		LookAction ? TEXT("ok") : TEXT("missing"));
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
