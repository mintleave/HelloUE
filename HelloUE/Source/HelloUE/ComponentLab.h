#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ComponentLab.generated.h"

class UStaticMeshComponent;
class UHelloTickComponent;

/**
 * W6 D2：组件实验台。
 *
 * 三件事一次说清：
 *   1. USceneComponent 有 Transform，能被挂父子（Mesh → ChildMesh）
 *   2. UActorComponent 没有 Transform（Ticker），但可以有自己的 Tick
 *   3. 运行时加组件要 NewObject + RegisterComponent（控制台命令 AddRuntimeComponent）
 *
 * 故意把 Actor 自己的 Tick 关掉：组件照样在跑，证明两套开关独立。
 */
UCLASS(Blueprintable)
class HELLOUE_API AComponentLab : public AActor
{
	GENERATED_BODY()

public:
	AComponentLab();

	virtual void BeginPlay() override;

	/** 运行时动态创建并注册一个网格组件 */
	void AddRuntimeMesh();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ComponentLab")
	TObjectPtr<UStaticMeshComponent> Mesh;

	/** 挂在 Mesh 上，带偏移：用来演示场景组件的父子关系 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ComponentLab")
	TObjectPtr<UStaticMeshComponent> ChildMesh;

	/** 纯逻辑组件：没有位置，但有 Tick */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ComponentLab")
	TObjectPtr<UHelloTickComponent> Ticker;

private:
	int32 RuntimeMeshCount = 0;
};
