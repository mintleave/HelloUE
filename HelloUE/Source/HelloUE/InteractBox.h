#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractBox.generated.h"

class UStaticMeshComponent;
class UInteractComponent;
class UPickupDataAsset;
class USoundBase;

/**
 * 一个"可以被交互"的方块。
 * 只对自定义通道 ECC_GameTraceChannel1（我们起名叫 Interact）响应 Block，
 * 所以射线用那个通道打过去时，只会打中这个东西，不会被地面、墙、别的方块挡住。
 *
 * W6 D3 起：交互能力不再写在 Actor 上，而是挂一个 UInteractComponent。
 * Actor 只负责"我长什么样 + 我有哪些组件"。
 */
UCLASS(Blueprintable)
class HELLOUE_API AInteractBox : public AActor
{
	GENERATED_BODY()

public:
	AInteractBox();

	virtual void BeginPlay() override;

	/** W7 D3：只在"缩放着消失"的过程中开启，动画结束就关掉 */
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Interact")
	TObjectPtr<UStaticMeshComponent> Mesh;

	/** 能力在这里：挂上它就"能交互" */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Interact")
	TObjectPtr<UInteractComponent> InteractComp;

	/** 交互发生时（由组件广播）→ 加收集分 */
	UFUNCTION()
	void HandleInteracted(AActor* InInstigator);

	/** 日志里用来区分是哪一个（没填 PickupData 时用它） */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interact")
	FString Label = TEXT("可交互方块");

	/**
	 * 道具数据（W7 D1）。
	 * 填了它，显示名和分数就从这里来——同一个 Actor 类可以做任意多种道具。
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickup")
	TObjectPtr<UPickupDataAsset> PickupData;

	/** 缩小到消失用多久（秒）。0 表示瞬间消失 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickup|Feedback")
	float ShrinkDuration = 0.25f;

	/** 拾取音效（可选，不填就不响） */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickup|Feedback")
	TObjectPtr<USoundBase> PickupSound;

private:
	bool bIsShrinking = false;
	float ShrinkElapsed = 0.f;
	FVector ShrinkStartScale = FVector::OneVector;
};
