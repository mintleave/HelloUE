#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "PickupTableRow.generated.h"

/**
 * W11 D3：物品数据表的一行。
 *
 * 和 W7 的 UPrimaryDataAsset 对比：
 *   - DataAsset：一种道具 = 一个资产文件（好找人、可单独引用）
 *   - DataTable：一张表 = 所有道具（好对比、好批量改、方便导入 CSV）
 */
USTRUCT(BlueprintType)
struct FHelloPickupRow : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pickup")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pickup")
	int32 Score = 10;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pickup")
	FLinearColor TintColor = FLinearColor::White;
};
