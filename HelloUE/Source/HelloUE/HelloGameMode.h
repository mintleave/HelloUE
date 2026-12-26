#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "GameFramework/GameModeBase.h"
#include "HelloGameMode.generated.h"

class UPickupDataAsset;
struct FHelloPickupRow;

/** W11 D2/D3：开局时生成一个道具的配置（位置 + 数据来源：DataAsset 或 DataTable 行） */
USTRUCT(BlueprintType)
struct FHelloPickupSpawn
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickup")
	FVector Location = FVector::ZeroVector;

	/** W7 的 DataAsset 来源（一种道具一个资产） */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickup")
	TObjectPtr<UPickupDataAsset> Data = nullptr;

	/** W11 D3 的 DataTable 来源（一行一个道具）；两者都填时优先 Data */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickup")
	FDataTableRowHandle RowHandle;
};

/**
 * W4 D4：参数化的 GameMode。
 * 数值用 EditDefaultsOnly 暴露出来，蓝图子类改默认值，关卡 World Settings 里选用哪个子类。
 *
 * W11 D2：改成"关卡里不用手工摆道具"——GameMode 开局自己生成两个可交互道具。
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

	/** W11 D2：开局要生成的道具（默认两个：红药水 + 金币） */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Match")
	TArray<FHelloPickupSpawn> PickupSpawns;

	UFUNCTION()
	void HandleMatchEnded();

protected:
	virtual void BeginPlay() override;

	void AwardKill();

	/** W11 D2：按 PickupSpawns 生成道具（在 BeginPlay 里调用） */
	void SpawnPickups();

	FTimerHandle ScoreTimer;
};
