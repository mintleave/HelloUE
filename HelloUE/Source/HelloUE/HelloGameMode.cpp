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
#include "PickupTableRow.h"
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

	// W11 D3：优先用数据表驱动的生成清单（一张表配所有道具）
	// 表不存在时退回 W7 的 DataAsset（保证没建表也能跑）
	static ConstructorHelpers::FObjectFinder<UDataTable> PickupTableFinder(TEXT("/Game/Data/DT_Pickups"));
	if (PickupTableFinder.Succeeded())
	{
		UDataTable* PickupTable = PickupTableFinder.Object;

		FHelloPickupSpawn PotionEntry;
		PotionEntry.Location = FVector(-250.f, -180.f, 30.f);
		PotionEntry.RowHandle.DataTable = PickupTable;
		PotionEntry.RowHandle.RowName = FName(TEXT("Potion"));
		PickupSpawns.Add(PotionEntry);

		FHelloPickupSpawn CoinEntry;
		CoinEntry.Location = FVector(-250.f, -40.f, 30.f);
		CoinEntry.RowHandle.DataTable = PickupTable;
		CoinEntry.RowHandle.RowName = FName(TEXT("Coin"));
		PickupSpawns.Add(CoinEntry);
	}
	else
	{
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
		// 解析名字（用于日志）：DataAsset 优先，其次 DataTable 行
		FString DisplayName;
		if (Entry.Data)
		{
			DisplayName = Entry.Data->DisplayName.ToString();
		}
		else if (!Entry.RowHandle.IsNull())
		{
			if (const FHelloPickupRow* Row = Entry.RowHandle.GetRow<FHelloPickupRow>(TEXT("SpawnPickups")))
			{
				DisplayName = Row->DisplayName.ToString();
			}
			else
			{
				UE_LOG(LogHelloUE, Warning, TEXT("[GameMode] 数据表里找不到行「%s」（表：%s），跳过"),
					*Entry.RowHandle.RowName.ToString(),
					Entry.RowHandle.DataTable ? *Entry.RowHandle.DataTable->GetName() : TEXT("空"));
				continue;
			}
		}
		else
		{
			continue;
		}

		const FTransform SpawnTransform(FRotator::ZeroRotator, Entry.Location);

		// 用 SpawnActorDeferred：先生成对象但**不调用 BeginPlay**。
		// 因为 AInteractBox::BeginPlay 会读 PickupData / PickupRow 来设置 Label，
		// 若用普通 SpawnActor，BeginPlay 已经先用旧值跑过了。
		AInteractBox* Box = World->SpawnActorDeferred<AInteractBox>(
			AInteractBox::StaticClass(), SpawnTransform, nullptr, nullptr,
			ESpawnActorCollisionHandlingMethod::AlwaysSpawn);

		if (Box == nullptr)
		{
			continue;
		}

		Box->PickupData = Entry.Data;       // 在 BeginPlay 之前把数据填好
		Box->PickupRow = Entry.RowHandle;
		Box->FinishSpawning(SpawnTransform);   // 这里才真正 BeginPlay

		++Spawned;
		UE_LOG(LogHelloUE, Warning, TEXT("[GameMode] 生成道具「%s」于 %s（来源：%s）"),
			*DisplayName, *Entry.Location.ToString(),
			Entry.Data ? TEXT("DataAsset") : TEXT("DataTable"));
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
