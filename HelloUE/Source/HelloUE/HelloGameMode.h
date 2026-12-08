#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "HelloGameMode.generated.h"

/**
 * W4 D4：参数化的 GameMode。
 * 数值用 EditDefaultsOnly 暴露出来，蓝图子类改默认值，关卡 World Settings 里选用哪个子类。
 */
UCLASS()
class HELLOUE_API AHelloGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AHelloGameMode();

	/** 比赛时长（秒） */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Match")
	float MatchTime = 60.f;

	/** 每次击杀加多少分 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Match")
	int32 ScorePerKill = 1;

	/** 收集多少个道具算通关（W7 D4） */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Match")
	int32 PickupsToWin = 2;

	UFUNCTION()
	void HandleMatchEnded();

protected:
	virtual void BeginPlay() override;

	void AwardKill();

	FTimerHandle ScoreTimer;
};
