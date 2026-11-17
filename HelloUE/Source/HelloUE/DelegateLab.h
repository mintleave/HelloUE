#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DelegateLab.generated.h"

/** 单播委托：只能绑定一个接收者 */
DECLARE_DELEGATE_OneParam(FOnPingDelegate, int32);

/**
 * W3 D1 实验台：单播委托的语义。
 * 绑定 -> 改绑（覆盖）-> 解绑，观察谁能收到通知。
 */
UCLASS()
class HELLOUE_API ADelegateLab : public AActor
{
	GENERATED_BODY()

public:
	ADelegateLab();

	virtual void BeginPlay() override;

	/** 委托本身就是一个成员变量，不是"声明即可用"的语言特性 */
	FOnPingDelegate OnPing;

	void HandlerA(int32 Value);
	void HandlerB(int32 Value);
};
