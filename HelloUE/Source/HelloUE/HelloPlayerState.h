#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "HelloPlayerState.generated.h"

/** 收集分变化：NewScore = 变化后的总分，Delta = 本次变化量 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnCollectedScoreChangedSignature, int32, NewScore, int32, Delta);

/**
 * W4 D3/D4：单个玩家的状态。
 * 名字、分数、击杀数这类"属于某个人"的数据放这里。
 *
 * W7 D2：新增"收集分"与它的变化事件。
 * 为什么要单独一个 CollectedScore 而不是复用基类的 Score？
 * 因为 APlayerState 自带一个 float Score（给传统记分板用的），
 * 同名会遮蔽基类成员 —— 这是第二次踩这个坑了（见问题清单 Q22）。
 */
UCLASS()
class HELLOUE_API AHelloPlayerState : public APlayerState
{
	GENERATED_BODY()

public:
	AHelloPlayerState();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Match")
	int32 Kills = 0;

	/** 捡道具累计的分数 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Match")
	int32 CollectedScore = 0;

	/** 分数变化时广播：HUD、音效、成就系统都来订阅它，不需要互相认识 */
	UPROPERTY(BlueprintAssignable, Category = "Match")
	FOnCollectedScoreChangedSignature OnCollectedScoreChanged;

	UFUNCTION(BlueprintCallable, Category = "Match")
	void AddKills(int32 Amount);

	UFUNCTION(BlueprintCallable, Category = "Match")
	void AddCollectedScore(int32 Amount);
};
