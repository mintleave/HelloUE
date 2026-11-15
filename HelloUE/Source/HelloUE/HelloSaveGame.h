#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "HelloSaveGame.generated.h"

/**
 * W2 D5：可存盘的配置对象。
 *
 * 实验结论（源码实证）：
 *   UGameplayStatics::SaveGameToSlot 用的是 FObjectAndNameAsStringProxyArchive，
 *   并没有把 ArIsSaveGame 设为 true；而 CPF_SaveGame 的过滤依赖它。
 *   所以在 5.7 里，SaveGame 说明符在这条路径上不产生过滤效果，
 *   真正决定"存不存"的是 Transient。
 */
UCLASS()
class HELLOUE_API UHelloSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY(SaveGame, BlueprintReadWrite, Category = "Save")
	int32 Difficulty = 1;

	UPROPERTY(SaveGame, BlueprintReadWrite, Category = "Save")
	FString PlayerName = TEXT("Guest");

	/** 标了 Transient：不参与序列化，读回来是默认值 0 */
	UPROPERTY(Transient, BlueprintReadWrite, Category = "Save")
	int32 TempValue = 0;
};
