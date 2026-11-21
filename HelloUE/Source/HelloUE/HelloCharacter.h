#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "HelloCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UStaticMeshComponent;

/**
 * W4 D1：最小可玩的角色。
 * ACharacter = Pawn + CharacterMovement + Capsule
 */
UCLASS(Blueprintable)
class HELLOUE_API AHelloCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AHelloCharacter();

	virtual void BeginPlay() override;
	virtual void PossessedBy(AController* NewController) override;

	/** 相机吊臂 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hello")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hello")
	TObjectPtr<UCameraComponent> FollowCamera;

	/** 临时外观：先用一个方块代替骨骼网格 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hello")
	TObjectPtr<UStaticMeshComponent> Body;
};
