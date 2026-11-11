#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "UObjectLab.generated.h"

class UHelloCounter;

/**
 * W2 D1 的实验台：观察 GC 怎么决定一个 UObject 的生死。
 * 拖进关卡 → PIE → 看 Output Log。
 */
UCLASS()
class HELLOUE_API AUObjectLab : public AActor
{
	GENERATED_BODY()

public:
	AUObjectLab();

	virtual void BeginPlay() override;

	/** 有 UPROPERTY 登记 → GC 认为它"活着" */
	UPROPERTY()
	TObjectPtr<UHelloCounter> StrongRef;

	/** 没有任何 UPROPERTY 引用，只留弱引用观察它是否被回收 */
	TWeakObjectPtr<UHelloCounter> WeakRef;

protected:
	void RunGCAndReport();

	FTimerHandle GCTimerHandle;
};
