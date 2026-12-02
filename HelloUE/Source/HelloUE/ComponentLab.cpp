#include "ComponentLab.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "HelloTickComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "HelloUE.h"

AComponentLab::AComponentLab()
{
	// 故意关掉 Actor 自己的 Tick：
	// 下面挂的 UHelloTickComponent 仍然会 tick，说明组件的 tick 是独立开关。
	PrimaryActorTick.bCanEverTick = false;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	SetRootComponent(Mesh);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMesh.Succeeded())
	{
		Mesh->SetStaticMesh(CubeMesh.Object);
	}
	Mesh->SetRelativeScale3D(FVector(0.5f, 0.5f, 0.5f));
	Mesh->SetCollisionProfileName(TEXT("BlockAllDynamic"));

	// 子组件：位置相对于父组件的局部坐标
	ChildMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ChildMesh"));
	ChildMesh->SetupAttachment(Mesh);
	ChildMesh->SetRelativeLocation(FVector(0.f, 120.f, 0.f));
	ChildMesh->SetRelativeScale3D(FVector(0.5f, 0.5f, 0.5f));
	ChildMesh->SetCollisionProfileName(TEXT("NoCollision"));
	if (CubeMesh.Succeeded())
	{
		ChildMesh->SetStaticMesh(CubeMesh.Object);
	}

	// 纯逻辑组件：没有位置，但会 tick
	Ticker = CreateDefaultSubobject<UHelloTickComponent>(TEXT("Ticker"));
	Ticker->Label = TEXT("Ticker");
}

void AComponentLab::BeginPlay()
{
	Super::BeginPlay();

	// 把自己身上所有组件列一遍：看哪些有 Transform、哪些没有
	TArray<UActorComponent*> Components;
	GetComponents(Components);

	UE_LOG(LogHelloUE, Warning, TEXT("[Comp] %s 一共有 %d 个组件："),
		*GetName(), Components.Num());

	for (UActorComponent* Comp : Components)
	{
		if (Comp == nullptr)
		{
			continue;
		}

		if (USceneComponent* SceneComp = Cast<USceneComponent>(Comp))
		{
			UE_LOG(LogHelloUE, Warning, TEXT("[Comp]   %-22s 场景组件，相对位置 %s"),
				*SceneComp->GetClass()->GetName(),
				*SceneComp->GetRelativeLocation().ToCompactString());
		}
		else
		{
			UE_LOG(LogHelloUE, Warning, TEXT("[Comp]   %-22s 纯逻辑组件（没有 Transform）"),
				*Comp->GetClass()->GetName());
		}
	}
}

void AComponentLab::AddRuntimeMesh()
{
	++RuntimeMeshCount;

	const FString CompNameStr = FString::Printf(TEXT("RuntimeMesh_%d"), RuntimeMeshCount);
	const FName CompName = MakeUniqueObjectName(this, UStaticMeshComponent::StaticClass(), FName(*CompNameStr));

	// ① NewObject：只在内存里造一个对象，它还不属于这个世界
	UStaticMeshComponent* NewMesh = NewObject<UStaticMeshComponent>(this, UStaticMeshComponent::StaticClass(), CompName);
	if (NewMesh == nullptr)
	{
		return;
	}

	NewMesh->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Sphere.Sphere")));

	// ② 注册前只能 SetupAttachment（它只是记下"我爸是谁"）
	NewMesh->SetupAttachment(Mesh);

	// ③ RegisterComponent：登记进世界。不调这一步，组件不会 tick、不会渲染、不参与碰撞
	NewMesh->RegisterComponent();

	// ④ 注册之后才能安全地设置变换
	NewMesh->SetRelativeLocation(FVector(0.f, -120.f * RuntimeMeshCount, 0.f));
	NewMesh->SetRelativeScale3D(FVector(0.25f, 0.25f, 0.25f));
	NewMesh->SetCollisionProfileName(TEXT("NoCollision"));

	TArray<UActorComponent*> Components;
	GetComponents(Components);
	UE_LOG(LogHelloUE, Warning, TEXT("[Comp] 运行时创建并注册了 %s，现在共有 %d 个组件"),
		*NewMesh->GetName(), Components.Num());
}
