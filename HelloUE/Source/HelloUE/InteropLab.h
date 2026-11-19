#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteropLab.generated.h"

/**
 * W3 D4 实验台：C++ 与蓝图互操作三件套。
 */
UCLASS(Blueprintable)
class HELLOUE_API AInteropLab : public AActor
{
	GENERATED_BODY()

public:
	AInteropLab();

	virtual void BeginPlay() override;

	/** ① BlueprintCallable：蓝图能调用这个 C++ 函数 */
	UFUNCTION(BlueprintCallable, Category = "Interop")
	int32 CppAdd(int32 A, int32 B);

	/** ② BlueprintImplementableEvent：C++ 只声明，蓝图负责实现 */
	UFUNCTION(BlueprintImplementableEvent, Category = "Interop")
	void OnBlueprintOnlyEvent(int32 Value);

	/** ③ BlueprintNativeEvent：C++ 有默认实现，蓝图可以覆盖 */
	UFUNCTION(BlueprintNativeEvent, Category = "Interop")
	void OnNativeEvent(int32 Value);
	virtual void OnNativeEvent_Implementation(int32 Value);
};
