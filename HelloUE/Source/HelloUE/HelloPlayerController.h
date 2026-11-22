#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "HelloPlayerController.generated.h"

/**
 * W4 D2 实验台：观察 PlayerController 的职责
 *   - 它是输入的入口
 *   - 它决定"相机看谁"（ViewTarget）
 */
UCLASS()
class HELLOUE_API AHelloPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AHelloPlayerController();

	virtual void BeginPlay() override;

protected:
	void SwitchViewToTarget();
	void SwitchViewBack();

	/** 用弱引用存"要看的另一个 Actor"：它可能先被销毁 */
	TWeakObjectPtr<AActor> OtherTarget;

	FTimerHandle SwitchTimerA;
	FTimerHandle SwitchTimerB;
};
