#include "InteractComponent.h"

#include "Components/PrimitiveComponent.h"
#include "GameFramework/Actor.h"
#include "HelloUE.h"

UInteractComponent::UInteractComponent()
{
	// 这个组件不需要 Tick：交互是"被调用"的，不是"每帧检查"的
	PrimaryComponentTick.bCanEverTick = false;
}

void UInteractComponent::BeginPlay()
{
	Super::BeginPlay();

	// 让宿主自动响应交互通道。
	// 为什么必须做：自定义通道 ECC_GameTraceChannel1 在 DefaultEngine.ini 里
	// 默认响应是 Ignore，而 BlockAll / BlockAllDynamic 这些内置预设
	// 只覆盖"引擎自带通道"，自定义通道一律走它自己的默认值。
	// 所以挂上这个组件 = 自动"能被打中"，不需要手工去 Details 里配碰撞。
	if (AActor* MyOwner = GetOwner())
	{
		TArray<UPrimitiveComponent*> PrimitiveComponents;
		MyOwner->GetComponents<UPrimitiveComponent>(PrimitiveComponents);

		for (UPrimitiveComponent* Prim : PrimitiveComponents)
		{
			Prim->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Block);
		}

		if (PrimitiveComponents.Num() == 0)
		{
			UE_LOG(LogHelloUE, Warning,
				TEXT("[Interact] %s 上的交互组件没有找到任何碰撞组件，射线打不到它（要给宿主加一个 Mesh）"),
				*MyOwner->GetName());
		}
	}

	UE_LOG(LogHelloUE, Warning, TEXT("[Interact] 组件就绪：%s（宿主 %s）"),
		*Label, GetOwner() ? *GetOwner()->GetName() : TEXT("?"));
}

void UInteractComponent::OnInteract_Implementation(AActor* InInstigator)
{
	AActor* MyOwner = GetOwner();

	UE_LOG(LogHelloUE, Warning, TEXT("[Interact] %s 被 %s 交互%s"),
		*Label,
		InInstigator ? *InInstigator->GetName() : TEXT("?"),
		bConsumeOnInteract ? TEXT(" —— 捡起来了") : TEXT(""));

	// 先广播：宿主（门、灯、开关……）自己决定要做什么
	OnInteracted.Broadcast(InInstigator);

	// 再执行默认的"消费"行为：从世界里拿走
	if (bConsumeOnInteract && MyOwner)
	{
		MyOwner->SetActorHiddenInGame(true);
		MyOwner->SetActorEnableCollision(false);
	}
}
