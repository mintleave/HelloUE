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
