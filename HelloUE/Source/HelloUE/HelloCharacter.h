#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "HelloCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UStaticMeshComponent;
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;

/**
 * W4 D5：可被玩家操作的角色。
 * Enhanced Input 最小闭环：映射上下文 + 两个动作 + 输入驱动 CharacterMovement。
 */
UCLASS(Blueprintable)
class HELLOUE_API AHelloCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AHelloCharacter();

	virtual void BeginPlay() override;
	virtual void PossessedBy(AController* NewController) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	/** 相机吊臂 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hello")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hello")
	TObjectPtr<UCameraComponent> FollowCamera;

	/** 临时外观：先用一个方块代替骨骼网格 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hello")
	TObjectPtr<UStaticMeshComponent> Body;

	// ---- 输入资产（默认从 /Game/Input/ 加载，也可以在这里手动指定）----

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> LookAction;

protected:
	void MoveInput(const FInputActionValue& Value);
	void LookInput(const FInputActionValue& Value);
};
