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

	// 把"规则里的数值"写给"状态类"
	if (AHelloGameState* GS = GetGameState<AHelloGameState>())
	{
		GS->RemainingTime = MatchTime;
		GS->CollectionTarget = PickupsToWin;
		GS->OnMatchEnded.AddDynamic(this, &AHelloGameMode::HandleMatchEnded);
	}

	UE_LOG(LogHelloUE, Warning, TEXT("[GameMode] 规则生效：时长 %.0f 秒，每次击杀 +%d，收集 %d 个通关"),
		MatchTime, ScorePerKill, PickupsToWin);

	GetWorldTimerManager().SetTimer(ScoreTimer, this, &AHelloGameMode::AwardKill, 2.f, true);
}

void AHelloGameMode::AwardKill()
{
	if (GameState == nullptr)
	{
		return;
	}

	for (APlayerState* PS : GameState->PlayerArray)
	{
		if (AHelloPlayerState* HelloPS = Cast<AHelloPlayerState>(PS))
		{
			HelloPS->AddKills(ScorePerKill);
		}
	}
}

void AHelloGameMode::HandleMatchEnded()
{
	GetWorldTimerManager().ClearTimer(ScoreTimer);

	const AHelloGameState* GS = GetGameState<AHelloGameState>();
	UE_LOG(LogHelloUE, Warning, TEXT("[GameMode] 收尾：停止计分。结果 = %s"),
		(GS && GS->WasClearedByCollection()) ? TEXT("通关") : TEXT("时间到"));
}
