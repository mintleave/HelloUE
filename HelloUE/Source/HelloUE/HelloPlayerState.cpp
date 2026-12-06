#include "HelloPlayerState.h"

#include "HelloUE.h"

AHelloPlayerState::AHelloPlayerState()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AHelloPlayerState::AddKills(int32 Amount)
{
	Kills += Amount;
	UE_LOG(LogHelloUE, Warning, TEXT("[PlayerState] 玩家 %s 击杀 +%d，累计 %d"),
		*GetPlayerName(), Amount, Kills);
}

void AHelloPlayerState::AddCollectedScore(int32 Amount)
{
	if (Amount == 0)
	{
		return;
	}

	CollectedScore += Amount;

	UE_LOG(LogHelloUE, Warning, TEXT("[PlayerState] 玩家 %s 收集 +%d，累计 %d"),
		*GetPlayerName(), Amount, CollectedScore);

	// 广播出去：谁关心谁订阅（W8 的 HUD 就会挂在这上面）
	OnCollectedScoreChanged.Broadcast(CollectedScore, Amount);
}
