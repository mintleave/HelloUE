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
		UE_LOG(LogHelloUE, Warning, TEXT("[GameState] 剩余时间 %.1f 秒（第 %d 回合），收集 %d/%d"),
			RemainingTime, RoundNumber, CollectedCount, CollectionTarget);
	}

	if (RemainingTime <= 0.f)
	{
		EndMatch(false);
	}
}

void AHelloGameState::NotifyPickupCollected()
{
	if (bFinished)
	{
		return;
	}

	++CollectedCount;

	UE_LOG(LogHelloUE, Warning, TEXT("[GameState] 收集进度 %d/%d"), CollectedCount, CollectionTarget);
	OnCollectionChanged.Broadcast(CollectedCount, CollectionTarget);

	if (CollectionTarget > 0 && CollectedCount >= CollectionTarget)
	{
		EndMatch(true);
	}
}

void AHelloGameState::EndMatch(bool bInByCollection){
	// 幂等：时间到和收集达标可能同时发生，只处理第一次
	if (bFinished)
	{
		return;
	}

	bFinished = true;
	bClearedByCollection = bInByCollection;

	SetActorTickEnabled(false);

	// 先记日志，再广播：
	// 广播是**同步**的，订阅者的日志会插在这一行前面，
	// 反过来写就会看到"GameMode 收尾"排在"比赛结束"之前，读起来很反。
	UE_LOG(LogHelloUE, Warning, TEXT("[GameState] 比赛结束 —— %s"),
		bInByCollection ? TEXT("收集达标（胜利）") : TEXT("时间到"));

	OnMatchEnded.Broadcast();
}

bool AHelloGameState::IsInteractionAllowed(const UObject* WorldContextObject)
{
	if (WorldContextObject == nullptr)
	{
		return true;
	}

	const UWorld* World = WorldContextObject->GetWorld();
	if (World == nullptr)
	{
		return true;
	}

	const AHelloGameState* GS = World->GetGameState<AHelloGameState>();
	return (GS == nullptr) || !GS->IsMatchOver();
}