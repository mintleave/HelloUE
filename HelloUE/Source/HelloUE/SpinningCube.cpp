#include "SpinningCube.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"
#include "HelloUE.h"

ASpinningCube::ASpinningCube()
{
	UE_LOG(LogHelloUE, Warning, TEXT("ctor: %s"), *GetName());

	// 默认 Actor 不参与 Tick，必须显式打开
	PrimaryActorTick.bCanEverTick = true;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(Root);
	Mesh->SetCollisionProfileName(TEXT("BlockAllDynamic"));

	Rotator = CreateDefaultSubobject<URotatorComponent>(TEXT("Rotator"));

	// ConstructorHelpers 只能在构造函数里用
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMesh.Succeeded())
	{
		Mesh->SetStaticMesh(CubeMesh.Object);
	}
}

void ASpinningCube::BeginPlay()
{
	Super::BeginPlay();

	BaseLocation = GetActorLocation();

	UE_LOG(LogHelloUE, Warning, TEXT("%s BeginPlay at %s"), *GetName(), *GetActorLocation().ToString());
}

void ASpinningCube::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	FVector NewLocation = BaseLocation;
	NewLocation.Z += FMath::Sin(GetWorld()->GetTimeSeconds() * BobSpeed) * BobAmplitude;
	SetActorLocation(NewLocation);
}
