#include "InteractBox.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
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
}

void AInteractBox::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogHelloUE, Warning, TEXT("[Interact] %s 就绪，位置 %s"), *Label, *GetActorLocation().ToString());
}

void AInteractBox::OnInteract_Implementation(AActor* InInstigator)
{
	UE_LOG(LogHelloUE, Warning, TEXT("[Interact] %s 被 %s 交互 —— 捡起来了"),
		*Label, InInstigator ? *InInstigator->GetName() : TEXT("?"));

	SetActorHiddenInGame(true);
	SetActorEnableCollision(false);
}
