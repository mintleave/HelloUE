#include "HealthComponent.h"

#include "HelloKit.h"

UHealthComponent::UHealthComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UHealthComponent::BeginPlay()
{
	Super::BeginPlay();

	CurrentHealth = MaxHealth;
	UE_LOG(LogHelloKit, Warning, TEXT("[Health] 初始化：%.0f / %.0f"), CurrentHealth, MaxHealth);
	OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
}

void UHealthComponent::ApplyDamage(float Amount)
{
	if (IsDead())
	{
		UE_LOG(LogHelloKit, Warning, TEXT("[Health] 已经死亡，忽略这次伤害 %.0f"), Amount);
		return;
	}

	CurrentHealth = FMath::Clamp(CurrentHealth - Amount, 0.f, MaxHealth);
	UE_LOG(LogHelloKit, Warning, TEXT("[Health] 受到 %.0f 伤害 -> %.0f / %.0f"), Amount, CurrentHealth, MaxHealth);

	OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);

	if (IsDead())
	{
		UE_LOG(LogHelloKit, Warning, TEXT("[Health] 生命归零，广播 OnDied"));
		OnDied.Broadcast();
	}
}
