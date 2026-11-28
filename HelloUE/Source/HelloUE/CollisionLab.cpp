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

void ACollisionLab::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	// 编辑器里也会跑到这里：改 Mode 之后视口立刻更新碰撞响应
	ApplyModeToCollision();
}

void ACollisionLab::ApplyModeToCollision()
{
	if (!Mesh)
	{
		return;
	}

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
}

void ACollisionLab::BeginPlay()
{
	Super::BeginPlay();

	ApplyModeToCollision();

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
