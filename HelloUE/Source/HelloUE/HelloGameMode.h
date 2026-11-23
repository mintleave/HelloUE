#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "HelloGameMode.generated.h"

/**
 * W4 D3：GameMode 只放"规则"——生成谁、用什么状态类、胜负怎么判。
 * 它不保存"比赛剩余时间"或"某玩家得分"（那是 GameState / PlayerState 的事）。
 */
UCLASS()
class HELLOUE_API AHelloGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AHelloGameMode();

protected:
	virtual void BeginPlay() override;

	/** 演示用：每 2 秒给所有玩家加一次击杀 */
	void AwardKill();

	FTimerHandle ScoreTimer;
};
