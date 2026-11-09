#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RotatorComponent.generated.h"

UCLASS(ClassGroup = (Hello), meta = (BlueprintSpawnableComponent))
class HELLOUE_API URotatorComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	URotatorComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** 每秒旋转多少度（每个轴分别计算） */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hello")
	FRotator RotationRate = FRotator(0.f, 90.f, 0.f);
};
