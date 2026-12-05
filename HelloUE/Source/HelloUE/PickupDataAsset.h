#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "PickupDataAsset.generated.h"

/**
 * W7 D1：一件道具的"数据"。
 *
 * 为什么要单独立一个资产，而不是在 Actor 上写死属性：
 *   - 数据可以复用：同一个"红药水"数据，被 10 个 Actor 引用
 *   - 数据可以批量改：改一次资产，引用它的所有东西都变
 *   - 数据可以给非程序员看懂：策划在 Content Browser 里就能改
 *   - 数据能被蓝图/C++/UI 共享，不需要互相知道对方的存在
 *
 * UPrimaryDataAsset 比普通 UDataAsset 多一个能力：能被 Asset Manager 当"主资产"管理，
 * 支持异步加载与 PrimaryAssetId 查询（W9 讲异步加载时会用到）。
 */
UCLASS(BlueprintType)
class HELLOUE_API UPickupDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	/** 显示名：日志、HUD 都用它 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pickup")
	FText DisplayName;

	/** 捡到后加多少分 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pickup")
	int32 Score = 10;

	/** 给以后 HUD 用的颜色标记 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pickup")
	FLinearColor TintColor = FLinearColor(1.f, 0.2f, 0.2f, 1.f);

	/**
	 * 声明这个资产属于 "Pickup" 这个主资产类型。
	 * 注意：光有这一行还不够——要在 DefaultEngine.ini 的 AssetManagerSettings 里
	 * 注册这个类型，Asset Manager 才会去扫描它（W9 讲异步加载时再做注册）。
	 * 现在写在这里，是为了让你先认识 PrimaryAssetId 这个概念。
	 */
	virtual FPrimaryAssetId GetPrimaryAssetId() const override
	{
		return FPrimaryAssetId(TEXT("Pickup"), GetFName());
	}
};
