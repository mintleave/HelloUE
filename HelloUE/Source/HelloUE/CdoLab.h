#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CdoLab.generated.h"

/**
 * W2 D4 实验台：观察 CDO（Class Default Object）链。
 * C++ 类 CDO -> 蓝图子类 CDO -> 关卡实例
 */
UCLASS(Blueprintable, ClassGroup = (Hello))
class HELLOUE_API ACdoLab : public AActor
{
	GENERATED_BODY()

public:
	ACdoLab();

	virtual void BeginPlay() override;

	/** 只能在类默认值里改：用来观察"蓝图默认值覆盖 C++ 默认值" */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "CDO")
	int32 DefaultValue = 10;

	/** 实例上也能改 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CDO")
	int32 InstanceValue = 20;
};
