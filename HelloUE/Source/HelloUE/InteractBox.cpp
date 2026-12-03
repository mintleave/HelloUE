#include "InteractBox.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "InteractComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "HelloUE.h"

AInteractBox::AInteractBox()
{
	PrimaryActorTick.bCanEverTick = false;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	SetRootComponent(Mesh);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMesh.Succeeded())
	{
		Mesh->SetStaticMesh(CubeMesh.Object);
	}

	Mesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	Mesh->SetCollisionObjectType(ECC_WorldDynamic);

	// 关键一行：只对"交互通道"响应阻断。
	// 别的物体就算挡在中间，这条射线也穿过它们，只看可交互物。
	Mesh->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Block);

	Mesh->SetRelativeScale3D(FVector(0.5f, 0.5f, 0.5f));

	// 能力组件：不占位置，只提供"能被交互"这件事
	InteractComp = CreateDefaultSubobject<UInteractComponent>(TEXT("InteractComponent"));
}

void AInteractBox::BeginPlay()
{
	Super::BeginPlay();

	// Actor 上的 Label 同步给组件，日志里就能看出是哪个东西被交互了
	if (InteractComp)
	{
		InteractComp->Label = Label;
	}

	UE_LOG(LogHelloUE, Warning, TEXT("[Interact] %s 就绪，位置 %s"), *Label, *GetActorLocation().ToString());
}
