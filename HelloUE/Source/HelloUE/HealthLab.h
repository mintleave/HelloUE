#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HealthLab.generated.h"

class UHealthComponent;

/** W3 D5 实验台：每秒掉 30 血，观察组件广播与蓝图表现 */
UCLASS(Blueprintable)
class HELLOUE_API AHealthLab : public AActor
{
	GENERATED_BODY()

public:
	AHealthLab();

	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Health")
	TObjectPtr<UHealthComponent> Health;

protected:
	UFUNCTION()
	void HandleHealthChanged(float NewHealth, float MaxHealth);

	UFUNCTION()
	void HandleDied();

	void TickDamage();

	FTimerHandle DamageTimer;
	int32 DamageTicks = 0;
};
