#include "HelloGameMode.h"

#include "Engine/World.h"
#include "GameFramework/PlayerState.h"
#include "HelloCharacter.h"
#include "HelloGameState.h"
#include "HelloPlayerController.h"
#include "HelloPlayerState.h"
#include "HelloUE.h"
#include "InteractBox.h"
#include "PickupDataAsset.h"
#include "TimerManager.h"
#include "UObject/ConstructorHelpers.h"

AHelloGameMode::AHelloGameMode()
{
	// 规则之一：玩家进来时生成什么
	DefaultPawnClass = AHelloCharacter::StaticClass();
	PlayerControllerClass = AHelloPlayerController::StaticClass();

	// 规则之二：用哪套状态类
	GameStateClass = AHelloGameState::StaticClass();
	PlayerStateClass = AHelloPlayerState::StaticClass();

	// W11 D2：开局要生成的道具（默认两个：红药水 + 金币）
	// 位置取在玩家出生点(-200, 0, 92)附近，Z=30 让它落在地面上。
	static ConstructorHelpers::FObjectFinder<UPickupDataAsset> PotionData(TEXT("/Game/Data/DA_Potion"));
	if (PotionData.Succeeded())
	{
		FHelloPickupSpawn Entry;
		Entry.Location = FVector(-250.f, -180.f, 30.f);
		Entry.Data = PotionData.Object;
		PickupSpawns.Add(Entry);
	}

	static ConstructorHelpers::FObjectFinder<UPickupDataAsset> CoinData(TEXT("/Game/Data/DA_Coin"));
	if (CoinData.Succeeded())
	{
		FHelloPickupSpawn Entry;
		Entry.Location = FVector(-250.f, -40.f, 30.f);
		Entry.Data = CoinData.Object;
		PickupSpawns.Add(Entry);
	}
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

	// W11 D2：关卡里不用手工摆道具了，开局自己生成
	SpawnPickups();
}

void AHelloGameMode::SpawnPickups()
{
	UWorld* World = GetWorld();
	if (World == nullptr)
	{
		return;
	}

	int32 Spawned = 0;

	for (const FHelloPickupSpawn& Entry : PickupSpawns)
	{
		if (Entry.Data == nullptr)
		{
			continue;
		}

		const FTransform SpawnTransform(FRotator::ZeroRotator, Entry.Location);

		// 用 SpawnActorDeferred：先生成对象但**不调用 BeginPlay**。
		// 因为 AInteractBox::BeginPlay 会读 PickupData 来设置 Label，
		// 若用普通 SpawnActor，BeginPlay 已经先用旧值跑过了。
		AInteractBox* Box = World->SpawnActorDeferred<AInteractBox>(
			AInteractBox::StaticClass(), SpawnTransform, nullptr, nullptr,
			ESpawnActorCollisionHandlingMethod::AlwaysSpawn);

		if (Box == nullptr)
		{
			continue;
		}

		Box->PickupData = Entry.Data;   // 在 BeginPlay 之前把数据填好
		Box->FinishSpawning(SpawnTransform);   // 这里才真正 BeginPlay

		++Spawned;
		UE_LOG(LogHelloUE, Warning, TEXT("[GameMode] 生成道具「%s」于 %s"),
			*Entry.Data->DisplayName.ToString(), *Entry.Location.ToString());
	}

	UE_LOG(LogHelloUE, Warning, TEXT("[GameMode] 生成器：共生成 %d 个道具"), Spawned);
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
