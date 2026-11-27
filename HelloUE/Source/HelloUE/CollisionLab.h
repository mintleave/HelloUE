#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CollisionLab.generated.h"

UENUM(BlueprintType)
enum class ECollisionLabMode : uint8
{
	/** 挡住玩家 */
	Block,
	/** 不挡，但会触发 Overlap 事件 */
	Overlap,
	/** 完全不参与碰撞，也不触发事件 */
	Ignore
};

/**
 * W5 D1：碰撞响应实验台。
 * 同一个类放三个实例，分别设 Block / Overlap / Ignore，走过去看差别。
 */
UCLASS(Blueprintable)
class HELLOUE_API ACollisionLab : public AActor
{
	GENERATED_BODY()

public:
	ACollisionLab();

	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Collision")
	TObjectPtr<UStaticMeshComponent> Mesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Collision")
	ECollisionLabMode Mode = ECollisionLabMode::Block;

	/** 日志里用来区分是哪一个 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Collision")
	FString Label = TEXT("Box");

protected:
	UFUNCTION()
	void HandleBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
		const FHitResult& SweepResult);

	UFUNCTION()
	void HandleEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
};
