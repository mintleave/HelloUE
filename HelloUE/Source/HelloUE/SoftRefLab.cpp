#include "SoftRefLab.h"

#include "Engine/AssetManager.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "HelloCharacter.h"
#include "Kismet/GameplayStatics.h"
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

void ASoftRefLab::LoadSoftAsync()
{
	if (SoftMesh.IsNull())
	{
		UE_LOG(LogHelloUE, Warning, TEXT("[SoftRef] SoftMesh 没有指定路径"));
		return;
	}

	UE_LOG(LogHelloUE, Warning, TEXT("[SoftRef] 发起异步加载：%s（此刻是否已在内存：%s）"),
		*SoftMesh.ToString(),
		SoftMesh.IsValid() ? TEXT("是（已加载，回调可能立刻触发）") : TEXT("否（未加载）"));

	// W9 D5：加载中的提示（至少显示 0.5 秒，避免一闪而过）—— W9 验收项
	if (AHelloCharacter* Character = Cast<AHelloCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0)))
	{
		Character->ShowTransientPrompt(TEXT("加载中…"), 0.5f);
	}

	AsyncStartSeconds = FPlatformTime::Seconds();

	// RequestAsyncLoad：把加载交给流式加载系统，**函数立刻返回**。
	// 加载完成后在游戏线程回调 OnSoftLoadComplete。
	LoadHandle = UAssetManager::GetStreamableManager().RequestAsyncLoad(
		SoftMesh.ToSoftObjectPath(),
		FStreamableDelegate::CreateUObject(this, &ASoftRefLab::OnSoftLoadComplete));

	UE_LOG(LogHelloUE, Warning, TEXT("[SoftRef] 请求已发出，主线程没有等待 —— 这就是异步的意义"));
}

void ASoftRefLab::OnSoftLoadComplete()
{
	const double CostMs = (FPlatformTime::Seconds() - AsyncStartSeconds) * 1000.0;

	UE_LOG(LogHelloUE, Warning, TEXT("[SoftRef] 异步加载回调：耗时 %.2f ms，IsValid=%s"),
		CostMs,
		SoftMesh.IsValid() ? TEXT("是") : TEXT("否"));

	if (SoftMesh.IsValid() && Mesh)
	{
		Mesh->SetStaticMesh(SoftMesh.Get());
	}

	// W9 D5：加载完成的提示
	if (AHelloCharacter* Character = Cast<AHelloCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0)))
	{
		Character->ShowTransientPrompt(FString::Printf(TEXT("%s 加载完成"), *SoftMesh.GetAssetName()), 1.2f);
	}
}