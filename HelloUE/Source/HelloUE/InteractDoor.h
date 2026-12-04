#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractDoor.generated.h"

class USceneComponent;
class UStaticMeshComponent;
class UInteractComponent;

/**
 * W6 D4：第二类可交互物 —— 门。
 *
 * 和 AInteractBox 用的是**同一个** UInteractComponent，
 * 区别只在"宿主决定做什么"：
 *   - 方块：bConsumeOnInteract = true  → 捡起来（消失）
 *   - 门  ：bConsumeOnInteract = false → 绑定 OnInteracted，自己转 90°
 *
 * 层级：Hinge（根，铰链）→ Mesh（门板，向一侧偏移）
 * 转的是 Hinge，所以门是"绕着铰链摆"，不是"绕着自己中心转"。
 */
UCLASS(Blueprintable)
class HELLOUE_API AInteractDoor : public AActor
{
	GENERATED_BODY()

public:
	AInteractDoor();

	virtual void BeginPlay() override;

	/** 铰链：转动它 = 开门 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Door")
	TObjectPtr<USceneComponent> Hinge;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Door")
	TObjectPtr<UStaticMeshComponent> Mesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Door")
	TObjectPtr<UInteractComponent> InteractComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Door")
	bool bIsOpen = false;

	/** 门的开合角度（度） */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
	float OpenAngle = 90.f;

protected:
	/** 绑到 InteractComp->OnInteracted 上 */
	UFUNCTION()
	void HandleInteracted(AActor* InInstigator);
};
