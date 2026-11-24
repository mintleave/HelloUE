#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "HelloGameState.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnMatchEnded);

/**
 * W4 D3：全局状态（所有客户端都有的数据）。
 * 这里放"比赛还剩多久""当前第几回合"这类全服共享的信息。
 */
UCLASS()
class HELLOUE_API AHelloGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	AHelloGameState();

	virtual void Tick(float DeltaSeconds) override;

	/** 剩余时间（秒） */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Match")
	float RemainingTime = 60.f;

	/** 回合数 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Match")
	int32 RoundNumber = 1;

	UFUNCTION(BlueprintPure, Category = "Match")
	bool IsMatchOver() const { return bFinished; }

	UPROPERTY(BlueprintAssignable) 
	FOnMatchEnded OnMatchEnded;

protected:
	float LogAccumulator = 0.f;
	bool bFinished = false;
};
