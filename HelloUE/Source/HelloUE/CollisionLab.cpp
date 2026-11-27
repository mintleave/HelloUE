#include "CollisionLab.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"
#include "HelloUE.h"

ACollisionLab::ACollisionLab()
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
	Mesh->SetGenerateOverlapEvents(true);
	Mesh->SetRelativeScale3D(FVector(1.f, 1.f, 2.f));
}

void ACollisionLab::BeginPlay()
{
	Super::BeginPlay();

	// 只改"对 Pawn 通道"的响应，其余通道保持默认
	switch (Mode)
	{
	case ECollisionLabMode::Block:
		Mesh->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
		break;

	case ECollisionLabMode::Overlap:
		Mesh->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
		break;

	case ECollisionLabMode::Ignore:
		Mesh->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
		break;
	}

	Mesh->OnComponentBeginOverlap.AddDynamic(this, &ACollisionLab::HandleBeginOverlap);
	Mesh->OnComponentEndOverlap.AddDynamic(this, &ACollisionLab::HandleEndOverlap);

	const TCHAR* ModeName = TEXT("Block");
	if (Mode == ECollisionLabMode::Overlap) { ModeName = TEXT("Overlap"); }
	else if (Mode == ECollisionLabMode::Ignore) { ModeName = TEXT("Ignore"); }

	UE_LOG(LogHelloUE, Warning, TEXT("[Collision] %s 模式=%s"), *Label, ModeName);
}

void ACollisionLab::HandleBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	UE_LOG(LogHelloUE, Warning, TEXT("[Collision] %s 被 %s 重叠进入"),
		*Label, OtherActor ? *OtherActor->GetName() : TEXT("?"));
}

void ACollisionLab::HandleEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	UE_LOG(LogHelloUE, Warning, TEXT("[Collision] %s 与 %s 结束重叠"),
		*Label, OtherActor ? *OtherActor->GetName() : TEXT("?"));
}
