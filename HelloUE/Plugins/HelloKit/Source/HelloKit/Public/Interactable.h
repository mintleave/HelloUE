#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Interactable.generated.h"

/**
 * W5 D3：可交互物接口。
 *
 * 注意这里有一对孪生类：
 *   UInteractable —— 带 U 前缀，是"反射壳"，只为了让引擎/JIT 认识这个类型，我们不碰它
 *   IInteractable —— 带 I 前缀，才是我们真正继承、真正写函数的地方
 *
 * 类比 Qt：这就是 C++ 里没有的那层"约定"——Qt 用基类虚函数，
 * UE 用接口是为了让一个类只"多一种能力"，不必抢走它唯一的基类。
 */
UINTERFACE(MinimalAPI, Blueprintable)
class UInteractable : public UInterface
{
	GENERATED_BODY()
};

class HELLOKIT_API IInteractable
{
	GENERATED_BODY()

public:
	/**
	 * 被交互时调用。Instigator = 是谁按的键。
	 * BlueprintNativeEvent：C++ 里实现 xxx_Implementation；
	 * 蓝图子类可以再覆写它，两边都能改。
	 */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interact")
	void OnInteract(AActor* InInstigator);
};
