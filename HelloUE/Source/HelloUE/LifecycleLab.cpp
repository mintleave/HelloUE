#include "LifecycleLab.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "TimerManager.h"
#include "UObject/ConstructorHelpers.h"
#include "HelloUE.h"

ALifecycleLab::ALifecycleLab()
{
	PrimaryActorTick.bCanEverTick = false;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	SetRootComponent(Mesh);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMesh.Succeeded())
	{
		Mesh->SetStaticMesh(CubeMesh.Object);
	}

	Mesh->SetCollisionProfileName(TEXT("NoCollision"));
	Mesh->SetRelativeScale3D(FVector(0.4f, 0.4f, 0.4f));

	// 注意：构造函数在 CDO 上也会跑一次，所以这行会在"加载类"时出现一次
	LogStage(TEXT("① 构造函数"));
}

void ALifecycleLab::LogStage(const TCHAR* Stage) const
{
	UE_LOG(LogHelloUE, Warning, TEXT("[Life] %-14s %s（%s）begun=%s"),
		Stage,
		*Label,
		*GetName(),
		HasActorBegunPlay() ? TEXT("是") : TEXT("否"));
}

const TCHAR* ALifecycleLab::EndPlayReasonToString(EEndPlayReason::Type Reason)
{
	switch (Reason)
	{
	case EEndPlayReason::Destroyed:          return TEXT("Destroyed（被销毁）");
	case EEndPlayReason::LevelTransition:    return TEXT("LevelTransition（关卡切换）");
	case EEndPlayReason::EndPlayInEditor:    return TEXT("EndPlayInEditor（PIE 结束）");
	case EEndPlayReason::RemovedFromWorld:   return TEXT("RemovedFromWorld（移出世界）");
	case EEndPlayReason::Quit:               return TEXT("Quit（退出游戏）");
	default:                                 return TEXT("未知");
	}
}

void ALifecycleLab::PostLoad()
{
	Super::PostLoad();
	LogStage(TEXT("② PostLoad"));
}

void ALifecycleLab::PostActorCreated()
{
	Super::PostActorCreated();
	LogStage(TEXT("③ PostActorCreated"));
}

void ALifecycleLab::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	LogStage(TEXT("④ OnConstruction"));
}

void ALifecycleLab::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	LogStage(TEXT("⑤ PostInitializeComponents"));
}

void ALifecycleLab::BeginPlay()
{
	Super::BeginPlay();

	LogStage(TEXT("⑥ BeginPlay"));

	if (AutoDestroySeconds > 0.f)
	{
		GetWorldTimerManager().SetTimer(DestroyTimer, this, &ALifecycleLab::HandleAutoDestroy, AutoDestroySeconds, false);
	}
}

void ALifecycleLab::HandleAutoDestroy()
{
	// 注意：Destroyed() 是"我死了"的通知回调，不是销毁动作；
	// 真正销毁要调 Destroy()。
	Destroy();
}

void ALifecycleLab::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	UE_LOG(LogHelloUE, Warning, TEXT("[Life] %-14s %s（%s），原因：%s"),
		TEXT("⑦ EndPlay"), *Label, *GetName(), EndPlayReasonToString(EndPlayReason));
}

void ALifecycleLab::Destroyed()
{
	LogStage(TEXT("⑧ Destroyed"));
	Super::Destroyed();
}

void ALifecycleLab::BeginDestroy()
{
	LogStage(TEXT("⑨ BeginDestroy"));
	Super::BeginDestroy();
}
