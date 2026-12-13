#include "SoftRefLab.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "HelloUE.h"

ASoftRefLab::ASoftRefLab()
{
	PrimaryActorTick.bCanEverTick = false;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	SetRootComponent(Mesh);
	Mesh->SetCollisionProfileName(TEXT("NoCollision"));
	Mesh->SetRelativeScale3D(FVector(0.6f, 0.6f, 0.6f));
}

void ASoftRefLab::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogHelloUE, Warning,
		TEXT("[SoftRef] BeginPlay：HardMesh=%s｜SoftMesh.IsValid()=%s｜SoftMesh 路径=%s"),
		HardMesh ? *HardMesh->GetName() : TEXT("空"),
		SoftMesh.IsValid() ? TEXT("是（已加载）") : TEXT("否（未加载）"),
		SoftMesh.IsNull() ? TEXT("（未指定）") : *SoftMesh.ToString());

	// 硬引用：如果指定了，直接就能用
	if (HardMesh && Mesh)
	{
		Mesh->SetStaticMesh(HardMesh);
	}
}

void ASoftRefLab::LoadSoftNow()
{
	if (SoftMesh.IsNull())
	{
		UE_LOG(LogHelloUE, Warning, TEXT("[SoftRef] SoftMesh 没有指定路径，先把它换成 Sky Sphere 或别的网格"));
		return;
	}

	if (SoftMesh.IsValid())
	{
		UE_LOG(LogHelloUE, Warning, TEXT("[SoftRef] SoftMesh 已经是加载状态，跳过"));
	}
	else
	{
		UE_LOG(LogHelloUE, Warning, TEXT("[SoftRef] 开始同步加载：%s"), *SoftMesh.ToString());

		const double StartSeconds = FPlatformTime::Seconds();
		UStaticMesh* Loaded = SoftMesh.LoadSynchronous();
		const double CostMs = (FPlatformTime::Seconds() - StartSeconds) * 1000.0;

		UE_LOG(LogHelloUE, Warning, TEXT("[SoftRef] 加载完成：耗时 %.2f ms，结果 %s，IsValid=%s"),
			CostMs,
			Loaded ? *Loaded->GetName() : TEXT("失败"),
			SoftMesh.IsValid() ? TEXT("是") : TEXT("否"));
	}

	if (SoftMesh.IsValid() && Mesh)
	{
		Mesh->SetStaticMesh(SoftMesh.Get());
	}
}
