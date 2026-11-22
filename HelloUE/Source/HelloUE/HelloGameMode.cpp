#include "HelloGameMode.h"

#include "HelloCharacter.h"
#include "HelloPlayerController.h"

AHelloGameMode::AHelloGameMode()
{
	// 玩家进入时生成的 Pawn 类型
	DefaultPawnClass = AHelloCharacter::StaticClass();

	// 玩家进入时使用的控制器类型
	PlayerControllerClass = AHelloPlayerController::StaticClass();
}
