#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interactable.h"
#include "InteractBox.generated.h"

/**
 * W5 D3：一个"可以被交互"的方块。
 * 只对自定义通道 ECC_GameTraceChannel1（我们起名叫 Interact）响应 Block，
 * 所以射线用那个通道打过去时，只会打中这个东西，不会被地面、墙、别的方块挡住。
 */
UCLASS(Blueprintable)
class HELLOUE_API AInteractBox : public AActor, public IInteractable
{
	GENERATED_BODY()

public:
	AInteractBox();

	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Interact")
	TObjectPtr<UStaticMeshComponent> Mesh;

	/** 日志里用来区分是哪一个 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interact")
	FString Label = TEXT("可交互方块");

	/** 接口实现：注意 C++ 里写的是 OnInteract_Implementation */
	virtual void OnInteract_Implementation(AActor* InInstigator) override;
};
