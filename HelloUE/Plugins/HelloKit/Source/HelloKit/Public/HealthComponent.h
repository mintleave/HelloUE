#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HealthComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHealthChanged, float, NewHealth, float, MaxHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDied);

/**
 * W3 验收：血量组件。
 * C++ 维护状态，蓝图订阅事件做表现。
 */
UCLASS(ClassGroup = (HelloKit), meta = (BlueprintSpawnableComponent))
class HELLOKIT_API UHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UHealthComponent();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
	float MaxHealth = 100.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Health")
	float CurrentHealth = 100.f;

	/** 血量变化时广播（蓝图可绑定） */
	UPROPERTY(BlueprintAssignable, Category = "Health")
	FOnHealthChanged OnHealthChanged;

	/** 死亡时广播，只广播一次 */
	UPROPERTY(BlueprintAssignable, Category = "Health")
	FOnDied OnDied;

	/** 承伤：钳制到 [0, Max]，死亡后忽略后续伤害 */
	UFUNCTION(BlueprintCallable, Category = "Health")
	void ApplyDamage(float Amount);

	UFUNCTION(BlueprintPure, Category = "Health")
	bool IsDead() const { return CurrentHealth <= 0.f; }

protected:
	virtual void BeginPlay() override;
};
