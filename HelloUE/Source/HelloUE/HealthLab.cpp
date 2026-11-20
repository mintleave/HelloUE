#include "HealthLab.h"

#include "HealthComponent.h"
#include "HelloUE.h"
#include "TimerManager.h"

AHealthLab::AHealthLab()
{
	PrimaryActorTick.bCanEverTick = false;

	USceneComponent* Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	Health = CreateDefaultSubobject<UHealthComponent>(TEXT("Health"));
}

void AHealthLab::BeginPlay()
{
	Super::BeginPlay();

	// C++ 侧订阅动态委托（监听者必须 UFUNCTION）
	Health->OnHealthChanged.AddDynamic(this, &AHealthLab::HandleHealthChanged);
	Health->OnDied.AddDynamic(this, &AHealthLab::HandleDied);

	UE_LOG(LogHelloUE, Warning, TEXT("===== 血量组件实验：每秒掉 30 血 ====="));
	GetWorldTimerManager().SetTimer(DamageTimer, this, &AHealthLab::TickDamage, 1.f, true);
}

void AHealthLab::HandleHealthChanged(float NewHealth, float MaxHealth)
{
	UE_LOG(LogHelloUE, Warning, TEXT("[监听者] 血量变化：%.0f / %.0f"), NewHealth, MaxHealth);
}

void AHealthLab::HandleDied()
{
	UE_LOG(LogHelloUE, Warning, TEXT("[监听者] 收到 OnDied，该做死亡表现了"));
}

void AHealthLab::TickDamage()
{
	++DamageTicks;
	Health->ApplyDamage(30.f);

	if (DamageTicks >= 5)
	{
		GetWorldTimerManager().ClearTimer(DamageTimer);
		UE_LOG(LogHelloUE, Warning, TEXT("===== 实验结束（第 5 次伤害应被忽略）====="));
	}
}
