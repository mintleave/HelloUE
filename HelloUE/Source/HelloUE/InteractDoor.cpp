#include "InteractDoor.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "HelloGameState.h"
#include "InteractComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "HelloUE.h"

AInteractDoor::AInteractDoor()
{
	PrimaryActorTick.bCanEverTick = false;

	// 根是铰链，不是门板：这样转根 = 门绕铰链摆开
	Hinge = CreateDefaultSubobject<USceneComponent>(TEXT("Hinge"));
	SetRootComponent(Hinge);

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(Hinge);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMesh.Succeeded())
	{
		Mesh->SetStaticMesh(CubeMesh.Object);
	}

	// 门板：厚 10cm、宽 100cm、高 200cm
	Mesh->SetRelativeScale3D(FVector(0.1f, 1.f, 2.f));
	// 往一侧偏移半个宽度，让门板的"边"落在铰链上
	Mesh->SetRelativeLocation(FVector(0.f, -50.f, 100.f));
	Mesh->SetCollisionProfileName(TEXT("BlockAllDynamic"));
	// 门对交互通道的响应由 UInteractComponent 在 BeginPlay 里自动设好

	InteractComp = CreateDefaultSubobject<UInteractComponent>(TEXT("InteractComponent"));
	InteractComp->Label = TEXT("门");
	// 门不能"捡起来消失"，它要自己决定开还是关
	InteractComp->bConsumeOnInteract = false;
}

void AInteractDoor::BeginPlay()
{
	Super::BeginPlay();

	if (InteractComp)
	{
		// 订阅组件广播：交互发生时调 HandleInteracted
		InteractComp->OnInteracted.AddDynamic(this, &AInteractDoor::HandleInteracted);
		// 把"比赛结束就不能交互"这条游戏规则**注入**给插件组件。
		// 插件本身不认识 AHelloGameState —— 这就是可复用组件的解耦方式。
		InteractComp->CanInteractFn = [this](const AActor* /*InInstigator*/)
		{
			return AHelloGameState::IsInteractionAllowed(this);
		};
	}

	UE_LOG(LogHelloUE, Warning, TEXT("[Door] %s 就绪（关闭状态）"), *GetName());
}

void AInteractDoor::HandleInteracted(AActor* InInstigator)
{
	bIsOpen = !bIsOpen;

	const float TargetYaw = bIsOpen ? OpenAngle : 0.f;
	Hinge->SetRelativeRotation(FRotator(0.f, TargetYaw, 0.f));

	UE_LOG(LogHelloUE, Warning, TEXT("[Door] %s %s（由 %s 触发）"),
		*GetName(),
		bIsOpen ? TEXT("打开") : TEXT("关闭"),
		InInstigator ? *InInstigator->GetName() : TEXT("?"));
}
