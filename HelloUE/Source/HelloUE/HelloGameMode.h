#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "HelloGameMode.generated.h"

/**
 * W4 D1：最小 GameMode。
 * GameMode 的职责之一：决定"玩家进来时生成什么 Pawn"。
 */
UCLASS()
class HELLOUE_API AHelloGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AHelloGameMode();
};
