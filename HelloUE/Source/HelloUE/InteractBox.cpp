#include "InteractBox.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "InteractComponent.h"
#include "GameFramework/Pawn.h"
#include "HelloPlayerState.h"
#include "PickupDataAsset.h"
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

	// 数据驱动：有数据就用数据的显示名，没有就退回手填的 Label
	if (PickupData)
	{
		if (InteractComp)
		{
			InteractComp->Label = PickupData->DisplayName.ToString();
		}

		UE_LOG(LogHelloUE, Warning, TEXT("[Pickup] %s 就绪：「%s」分数 %d"),
			*GetName(), *PickupData->DisplayName.ToString(), PickupData->Score);
	}
	else
	{
		if (InteractComp)
		{
			InteractComp->Label = Label;
		}

		UE_LOG(LogHelloUE, Warning, TEXT("[Pickup] %s 没有指定 PickupData，先用手填的 Label「%s」"),
			*GetName(), *Label);
	}

	// 订阅组件的广播：交互发生 → HandleInteracted → 给玩家加分
	if (InteractComp)
	{
		InteractComp->OnInteracted.AddDynamic(this, &AInteractBox::HandleInteracted);
	}
}

void AInteractBox::HandleInteracted(AActor* InInstigator)
{
	if (!PickupData)
	{
		return;
	}

	// 谁按的键，就给谁加分：Instigator → Pawn → PlayerState
	APawn* Pawn = Cast<APawn>(InInstigator);
	AHelloPlayerState* PS = Pawn ? Pawn->GetPlayerState<AHelloPlayerState>() : nullptr;

	if (PS == nullptr)
	{
		UE_LOG(LogHelloUE, Warning, TEXT("[Pickup] %s 的交互者没有 AHelloPlayerState，加不了分"), *GetName());
		return;
	}

	PS->AddCollectedScore(PickupData->Score);
}
