#include "HelloGameState.h"

#include "HelloUE.h"

AHelloGameState::AHelloGameState()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AHelloGameState::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (bFinished)
	{
		return;
	}

	RemainingTime = FMath::Max(0.f, RemainingTime - DeltaSeconds);

	LogAccumulator += DeltaSeconds;
	if (LogAccumulator >= 5.f)
	{
		LogAccumulator = 0.f;
		UE_LOG(LogHelloUE, Warning, TEXT("[GameState] 剩余时间 %.1f 秒（第 %d 回合）"),
			RemainingTime, RoundNumber);
	}

	if (RemainingTime <= 0.f)
	{
		bFinished = true;
		SetActorTickEnabled(false);
		OnMatchEnded.Broadcast();
		UE_LOG(LogHelloUE, Warning, TEXT("[GameState] 比赛结束"));
	}
}
