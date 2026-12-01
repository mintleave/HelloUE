#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LifecycleLab.generated.h"

class UStaticMeshComponent;

/**
 * W6 D1：Actor 生命周期的"探头"。
 * 每个阶段都往日志里写一行，用来看清顺序。
 *
 * 想看到的效果：
 *   - 关卡里放一个 → 启动编辑器时只有 OnConstruction（没有 BeginPlay）
 *   - PIE 开始 → BeginPlay
 *   - PIE 结束 / 被销毁 → EndPlay → Destroyed → BeginDestroy
 *   - 运行时 Spawn 一个 → PostActorCreated 也会出现（关卡加载的不会）
 */
UCLASS(Blueprintable)
class HELLOUE_API ALifecycleLab : public AActor
{
	GENERATED_BODY()

public:
	ALifecycleLab();

	// ---- UObject 层 ----
	virtual void PostLoad() override;
	virtual void BeginDestroy() override;

	// ---- AActor 层 ----
	virtual void PostActorCreated() override;
	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void PostInitializeComponents() override;
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void Destroyed() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Lifecycle")
	TObjectPtr<UStaticMeshComponent> Mesh;

	/** 日志里用来区分是哪一次实例 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lifecycle")
	FString Label = TEXT("样本");

	/** >0 时，BeginPlay 之后这么多秒自动销毁（方便看完整流程） */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lifecycle")
	float AutoDestroySeconds = 0.f;

protected:
	void LogStage(const TCHAR* Stage) const;
	static const TCHAR* EndPlayReasonToString(EEndPlayReason::Type Reason);

	/** 定时器到点后真正销毁自己（Destroyed() 只是"通知"，不会销毁） */
	void HandleAutoDestroy();

	FTimerHandle DestroyTimer;
};
