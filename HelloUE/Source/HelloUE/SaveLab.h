#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SaveLab.generated.h"

/**
 * W2 D5 验收实验台：
 *   第一次 PIE -> 存档不存在，创建并存盘
 *   第二次 PIE -> 从存档读回，验证哪些字段被保存了
 */
UCLASS()
class HELLOUE_API ASaveLab : public AActor
{
	GENERATED_BODY()

public:
	ASaveLab();

	virtual void BeginPlay() override;

	/** 存档槽名，方便同时做多个实验 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	FString SlotName = TEXT("HelloSlot");
};
