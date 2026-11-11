#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RotatorComponent.generated.h"

class USceneComponent;

UCLASS(ClassGroup = (Hello), meta = (BlueprintSpawnableComponent))
class HELLOUE_API URotatorComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	URotatorComponent();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** 每秒旋转多少度（Pitch/Yaw/Roll 三个轴分别计算） */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hello")
	FRotator RotationRate = FRotator(0.f, 90.f, 0.f);

	/** 要旋转的组件名（留空 = 宿主根组件）。填组件树里的名字，例如 OrbitPivot */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hello")
	FName TargetComponentName;

private:
	void ResolveTarget();

	/** 解析结果缓存，避免每帧遍历组件 */
	UPROPERTY(Transient)
	TObjectPtr<USceneComponent> ResolvedTarget;
};
