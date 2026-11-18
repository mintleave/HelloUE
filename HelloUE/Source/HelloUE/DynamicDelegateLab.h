#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DynamicDelegateLab.generated.h"

/** 动态多播委托：带反射信息，蓝图可订阅 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPingDynamic, int32, Value);

/**
 * W3 D3 实验台：动态委托。
 * C++ 侧 AddDynamic 订阅，蓝图侧用 BlueprintAssignable 绑定事件。
 */
UCLASS(Blueprintable)
class HELLOUE_API ADynamicDelegateLab : public AActor
{
	GENERATED_BODY()

public:
	ADynamicDelegateLab();

	virtual void BeginPlay() override;

	/** BlueprintAssignable：蓝图里可以 Bind Event 到这个委托 */
	UPROPERTY(BlueprintAssignable, Category = "Hello")
	FOnPingDynamic OnPingDynamic;

	/** 广播几次 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hello")
	int32 BroadcastCount = 3;

protected:
	void TimerBroadcast();

	/** 动态委托只能绑定 UFUNCTION */
	UFUNCTION()
	void OnPingCpp(int32 Value);

	FTimerHandle TimerHandle;
	int32 BroadcastIndex = 0;
};
