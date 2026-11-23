#include "HelloGameMode.h"

#include "GameFramework/PlayerState.h"
#include "HelloCharacter.h"
#include "HelloGameState.h"
#include "HelloPlayerController.h"
#include "HelloPlayerState.h"
#include "HelloUE.h"
#include "TimerManager.h"

AHelloGameMode::AHelloGameMode()
{
	// 规则之一：玩家进来时生成什么
	DefaultPawnClass = AHelloCharacter::StaticClass();
	PlayerControllerClass = AHelloPlayerController::StaticClass();

	// 规则之二：用哪套状态类
	GameStateClass = AHelloGameState::StaticClass();
	PlayerStateClass = AHelloPlayerState::StaticClass();
}

void AHelloGameMode::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogHelloUE, Warning, TEXT("[GameMode] BeginPlay：规则生效，每 2 秒给玩家加一次击杀"));
	GetWorldTimerManager().SetTimer(ScoreTimer, this, &AHelloGameMode::AwardKill, 2.f, true);
}

void AHelloGameMode::AwardKill()
{
	UE_LOG(LogHelloUE, Warning, TEXT("[GameMode] PlayerArray 里有 %d 个玩家"), GameState->PlayerArray.Num());

	if (GameState == nullptr)
	{
		return;
	}

	for (APlayerState* PS : GameState->PlayerArray)
	{
		if (AHelloPlayerState* HelloPS = Cast<AHelloPlayerState>(PS))
		{
			HelloPS->AddKill();
		}
	}
}
