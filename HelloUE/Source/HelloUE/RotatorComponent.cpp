#include "RotatorComponent.h"

#include "GameFramework/Actor.h"

URotatorComponent::URotatorComponent()
{
	// 组件默认不参与 Tick，必须显式打开（和 Actor 一样）
	PrimaryComponentTick.bCanEverTick = true;
}

void URotatorComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (AActor* Owner = GetOwner())
	{
		Owner->AddActorLocalRotation(RotationRate * DeltaTime);
	}
}
