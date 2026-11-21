#include "HelloGameMode.h"

#include "HelloCharacter.h"

AHelloGameMode::AHelloGameMode()
{
	// 玩家进入时生成的 Pawn 类型
	DefaultPawnClass = AHelloCharacter::StaticClass();
}
