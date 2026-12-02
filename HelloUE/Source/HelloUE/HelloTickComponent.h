#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HelloTickComponent.generated.h"

/**
 * W6 D2：一个"纯逻辑"组件。
 *
 * 它继承自 UActorComponent —— **没有 Transform，没有位置，不能挂在别人身上**。
 * 存在的意义就一件事：自己有 Tick，独立于 Actor 的 Tick 运行。
 *
 * 对比：USceneComponent 才有位置和父子关系（UStaticMeshComponent 是它的子类）。
 */
UCLASS(ClassGroup = (HelloUE), meta = (BlueprintSpawnableComponent))
class HELLOUE_API UHelloTickComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UHelloTickComponent();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
		FActorComponentTickFunction* ThisTickFunction) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	/** 日志里用来区分是哪一个 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HelloTick")
	FString Label = TEXT("Ticker");

	/** 每隔多少秒打一行日志（不要每帧打，会淹掉日志） */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HelloTick")
	float LogInterval = 1.f;

private:
	float AccumulatedTime = 0.f;
	int32 TotalTicks = 0;
};
