#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractBox.generated.h"

class UStaticMeshComponent;
class UInteractComponent;

/**
 * 一个"可以被交互"的方块。
 * 只对自定义通道 ECC_GameTraceChannel1（我们起名叫 Interact）响应 Block，
 * 所以射线用那个通道打过去时，只会打中这个东西，不会被地面、墙、别的方块挡住。
 *
 * W6 D3 起：交互能力不再写在 Actor 上，而是挂一个 UInteractComponent。
 * Actor 只负责"我长什么样 + 我有哪些组件"。
 */
UCLASS(Blueprintable)
class HELLOUE_API AInteractBox : public AActor
{
	GENERATED_BODY()

public:
	AInteractBox();

	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Interact")
	TObjectPtr<UStaticMeshComponent> Mesh;

	/** 能力在这里：挂上它就"能交互" */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Interact")
	TObjectPtr<UInteractComponent> InteractComp;

	/** 日志里用来区分是哪一个（会同步到组件上） */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interact")
	FString Label = TEXT("可交互方块");
};
