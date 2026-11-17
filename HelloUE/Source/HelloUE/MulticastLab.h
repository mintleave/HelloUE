#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MulticastLab.generated.h"

/** 多播委托：可以挂多个接收者 */
DECLARE_MULTICAST_DELEGATE_OneParam(FPingDelegate, int32);

class UPingListener;

/**
 * W3 D2 实验台：多播委托的绑定与生命周期。
 *   广播 #1：A / B / Lambda 都在
 *   强制 GC 后广播 #2：B 已被回收，应被自动跳过
 *   移除 Lambda 句柄后广播 #3：只剩 A
 */
UCLASS()
class HELLOUE_API AMulticastLab : public AActor
{
	GENERATED_BODY()

public:
	AMulticastLab();

	virtual void BeginPlay() override;

	FPingDelegate OnPing;

protected:
	void StepGCAndBroadcast();
	void StepRemoveAndBroadcast();

	/** 有 UPROPERTY 保存 -> 不会被 GC */
	UPROPERTY()
	TObjectPtr<UPingListener> ListenerA;

	UPROPERTY()
	TObjectPtr<UPingListener> ListenerB;

	FDelegateHandle LambdaHandle;
	FTimerHandle StepTimer;
};
