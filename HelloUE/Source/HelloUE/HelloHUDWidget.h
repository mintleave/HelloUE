#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "HelloHUDWidget.generated.h"

class UTextBlock;

/**
 * W8 D2：HUD 的 C++ 基类。
 *
 * 关键机制是 meta = (BindWidget)：
 *   蓝图（WBP_HUD）里同名的控件，会在 Initialize 时被自动塞进这些指针。
 *   名字对不上 = 编译期报错（不是运行时黑屏），这是它最大的价值。
 *
 * 蓝图侧要求：父类改成 HelloHUDWidget，且里面必须有两个名为
 * ScoreText / ProgressText 的「文本」控件。
 */
UCLASS(Abstract)
class HELLOUE_API UHelloHUDWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** 控件树建好之后调用（C++ 侧的 Construct 钩子） */
	virtual void NativeConstruct() override;

	UFUNCTION(BlueprintCallable, Category = "Hello|UI")
	void SetScoreText(int32 NewScore);

	UFUNCTION(BlueprintCallable, Category = "Hello|UI")
	void SetProgressText(int32 Current, int32 Target);

protected:
	/** 必须在蓝图里存在同名「文本」控件，否则编译报错 */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ScoreText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ProgressText;
};
