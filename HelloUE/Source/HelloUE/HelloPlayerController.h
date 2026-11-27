#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "HelloPlayerController.generated.h"

/**
 * 玩家的控制器：
 *   - 输入入口（引擎把按键派发给它，再由它分发给 Pawn 的输入组件）
 *   - 相机管理（决定"看谁"：ViewTarget）
 *
 * 注意：PlayerController 必须保持 Tick 开启，
 * 引擎的输入处理链 TickActor -> PlayerTick -> ProcessPlayerInput 挂在它上面。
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
