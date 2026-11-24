#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "HelloPlayerState.generated.h"

/**
 * W4 D3/D4：单个玩家的状态。
 * 名字、分数、击杀数这类"属于某个人"的数据放这里。
 */
UCLASS()
class HELLOUE_API AHelloPlayerState : public APlayerState
{
	GENERATED_BODY()

public:
	AHelloPlayerState();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Match")
	int32 Kills = 0;

	UFUNCTION(BlueprintCallable, Category = "Match")
	void AddKills(int32 Amount);
};
