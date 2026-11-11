#include "RotatorComponent.h"

#include "GameFramework/Actor.h"
#include "Components/SceneComponent.h"
#include "HelloUE.h"

URotatorComponent::URotatorComponent()
{
	// 组件默认不参与 Tick，必须显式打开（和 Actor 一样）
	PrimaryComponentTick.bCanEverTick = true;
}

void URotatorComponent::BeginPlay()
{
	Super::BeginPlay();

	// BeginPlay 时组件树已经全部就位，是解析引用的最佳时机
	ResolveTarget();
}

void URotatorComponent::ResolveTarget()
{
	ResolvedTarget = nullptr;

	AActor* Owner = GetOwner();
	if (Owner == nullptr)
	{
		return;
	}

	// 指定了名字就按名字找（蓝图里组件间引用不能靠资源选择器，只能靠名字或 Tag）
	if (!TargetComponentName.IsNone())
	{
		TArray<USceneComponent*> SceneComponents;
		Owner->GetComponents<USceneComponent>(SceneComponents);

		for (USceneComponent* Component : SceneComponents)
		{
			if (Component != nullptr && Component->GetFName() == TargetComponentName)
			{
				ResolvedTarget = Component;
				return;
			}
		}

		UE_LOG(LogHelloUE, Warning, TEXT("[%s] 找不到名为 '%s' 的组件，回退到根组件"),
			*GetName(), *TargetComponentName.ToString());
	}

	// 没指定（或没找到）就转宿主自己的根组件 —— 保持原来"自转"的行为
	ResolvedTarget = Owner->GetRootComponent();
}

void URotatorComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (ResolvedTarget != nullptr)
	{
		ResolvedTarget->AddLocalRotation(RotationRate * DeltaTime);
	}
}
