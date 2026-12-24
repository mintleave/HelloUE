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
 * 可被玩家操作的角色。
 * Enhanced Input：IMC 映射上下文 + IA_Move / IA_Look + AddMovementInput。
 */
UCLASS(Blueprintable)
class HELLOUE_API AHelloCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AHelloCharacter();

	virtual void BeginPlay() override;
	/** W11 D2 修复：销毁时把 Slate 提示控件从视口里摘掉，否则重载关卡后旧文字还留在屏幕上 */
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void PossessedBy(AController* NewController) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	/** W7 D3：定期检查准星对准了什么（不是每帧） */
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hello")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hello")
	TObjectPtr<UCameraComponent> FollowCamera;

	/** 临时外观：先用一个方块代替骨骼网格 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hello")
	TObjectPtr<UStaticMeshComponent> Body;

	// ---- 输入资产（默认从 /Game/Input/ 加载，也可以在蓝图里手动指定）----

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> InteractAction;

	/**
	 * 交互射线长度（cm）。注意起点是相机，第三人称下相机在身后 CameraBoom 的长度处，
	 * 所以这个值 = 相机距离，实际有效范围要减掉臂长。
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hello|Interact")
	float InteractDistance = 800.f;

	/**
	 * 朝准星方向打一条交互射线，命中实现 IInteractable 的物体就触发交互。
	 * 公开：PlayerController 的控制台命令也会转发到这里（调试后门）。
	 */
	void DoInteract();

	/** 指定距离的交互（调试用，控制台命令 InteractDistance 会调它） */
	void DoInteractWithDistance(float Distance);

	/** W9 D5：临时提示（覆盖准星提示一段时间），例如"加载中…" */
	void ShowTransientPrompt(const FString& Text, float Duration = 0.6f);

	/** 准星检测间隔（秒）。每帧做射线没必要，0.1 秒足够人眼察觉 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hello|Interact")
	float FocusCheckInterval = 0.1f;

	/** 是否在命中的物体上方画名字（W8 D4 起默认关，改用 Slate 提示） */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hello|Interact")
	bool bShowFocusDebug = false;

private:
	float FocusAccumulator = 0.f;
	TWeakObjectPtr<AActor> FocusedActor;

	/** 取一个 Actor 的可交互名字（优先用组件的 Label） */
	FString GetInteractLabel(AActor* Actor) const;

	/** W8 D4：纯 Slate 的"按 E 拾取 X"提示 */
	TSharedPtr<class SInteractPrompt> InteractPrompt;

	void UpdatePrompt();

	/** W9 D5：临时提示的文本与到期时间 */
	FString TransientPromptText;
	float TransientPromptEndTime = 0.f;

protected:
	void MoveInput(const FInputActionValue& Value);
	void LookInput(const FInputActionValue& Value);
};
