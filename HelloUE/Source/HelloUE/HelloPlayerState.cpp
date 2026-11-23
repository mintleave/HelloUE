#include "HelloPlayerState.h"

#include "HelloUE.h"

AHelloPlayerState::AHelloPlayerState()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AHelloPlayerState::AddKill()
{
	++Kills;
	UE_LOG(LogHelloUE, Warning, TEXT("[PlayerState] 玩家 %s 击杀 +1，累计 %d"),
		*GetPlayerName(), Kills);
}
