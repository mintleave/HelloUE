#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "HelloGameState.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnMatchEnded);

/** 收集进度变化：NewCount = 已收集，Target = 目标数 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnCollectionChangedSignature, int32, NewCount, int32, Target);

/**
 * W4 D3：全局状态（所有客户端都有的数据）。
 * 这里放"比赛还剩多久""当前第几回合"这类全服共享的信息。
 *
 * W7 D4：新增收集进度与"结束原因"。
 * 结束有两种：时间到 / 收集达标——两者都走同一个 EndMatch()。
 */
UCLASS()
class HELLOUE_API AHelloGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	AHelloGameState();

	virtual void Tick(float DeltaSeconds) override;

	/** 剩余时间（秒） */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Match")
	float RemainingTime = 60.f;

	/** 回合数 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Match")
	int32 RoundNumber = 1;

	/** 已收集道具数 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Match")
	int32 CollectedCount = 0;

	/** 通关需要收集多少个（由 GameMode 在 BeginPlay 写入） */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Match")
	int32 CollectionTarget = 0;

	UFUNCTION(BlueprintPure, Category = "Match")
	bool IsMatchOver() const { return bFinished; }

	/** 是否因为"收集达标"结束的（否则就是时间到） */
	UFUNCTION(BlueprintPure, Category = "Match")
	bool WasClearedByCollection() const { return bClearedByCollection; }

	UPROPERTY(BlueprintAssignable)
	FOnMatchEnded OnMatchEnded;

	/** 每收集一个道具调一次；达标会自动结束比赛 */
	UFUNCTION(BlueprintCallable, Category = "Match")
	void NotifyPickupCollected();

	/** 结束比赛（幂等：多次调用只生效一次） */
	UFUNCTION(BlueprintCallable, Category = "Match")
	void EndMatch(bool bInByCollection);

	/**
	 * 便捷判断：当前是否允许交互（比赛没结束就允许）。
	 * 这是游戏侧注入给 HelloKit 组件的规则——插件不认识 GameState。
	 */
	static bool IsInteractionAllowed(const UObject* WorldContextObject);

	UPROPERTY(BlueprintAssignable, Category = "Match")
	FOnCollectionChangedSignature OnCollectionChanged;

protected:
	float LogAccumulator = 0.f;
	bool bFinished = false;
	bool bClearedByCollection = false;
};
