#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Interactable.h"
#include "InteractComponent.generated.h"

/** 交互发生时广播：Instigator 是谁按的键 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInteractedSignature, AActor*, InInstigator);

/**
 * W6 D3：把"能交互"这件事做成组件。
 *
 * 关键点：组件自己实现了 IInteractable，所以
 *   - 任何 Actor 只要挂上这个组件，就自动变成可交互物，**不用改那个 Actor 的类**
 *   - 方块挂上、门挂上、拉杆挂上，都是同一份逻辑
 *
 * W6 D4 起：组件升级成"触发器"——只管发出"我被交互了"的通知（OnInteracted），
 * 具体做什么由宿主决定：方块选择消失（bConsumeOnInteract），门选择旋转（绑定委托）。
 *
 * 这就是从"写类"升级到"写能力"。
 */
UCLASS(ClassGroup = (HelloKit), meta = (BlueprintSpawnableComponent), Blueprintable)
class HELLOKIT_API UInteractComponent : public UActorComponent, public IInteractable
{
	GENERATED_BODY()

public:
	UInteractComponent();

	virtual void BeginPlay() override;

	/** IInteractable 的实现：注意是 _Implementation 后缀 */
	virtual void OnInteract_Implementation(AActor* InInstigator) override;

	/** 日志里用来区分是哪一个 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interact")
	FString Label = TEXT("可交互物");

	/** 交互后是否"消失"（隐藏 + 关碰撞）。关门/开灯这类应该设成 false */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interact")
	bool bConsumeOnInteract = true;

	/**
	 * 每次被交互都会广播。宿主可以绑定它来做自己的事（开门、开灯、扣血……）。
	 * BlueprintAssignable：蓝图里也能直接绑。
	 */
	UPROPERTY(BlueprintAssignable, Category = "Interact")
	FOnInteractedSignature OnInteracted;

	/** 组件级总开关：关掉之后任何入口都交互不了 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interact")
	bool bInteractionEnabled = true;

	/**
	 * 可注入的"能不能交互"判断（C++ 用）。
	 *
	 * 这是插件与游戏之间的解耦点：插件不认识"比赛结束""背包满了"这类规则，
	 * 由游戏在运行时把判断注入进来。为空时只看 bInteractionEnabled。
	 */
	TFunction<bool(const AActor* /*InInstigator*/)> CanInteractFn;
};
