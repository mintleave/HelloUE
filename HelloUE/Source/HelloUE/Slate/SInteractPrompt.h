#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"
#include "Widgets/DeclarativeSyntaxSupport.h"

/**
 * W8 D4：最小 Slate 控件（不经过 UMG）。
 *
 * SCompoundWidget = 组合控件：它自己就是一棵控件树，靠 Construct 里的
 * SNew(...) 声明式语法搭出来。没有蓝图、没有 UObject、没有 GC。
 *
 * 用途：屏幕下方居中的"按 E 拾取 XXX"提示——替代 W7 里那个 DrawDebugString。
 */
class SInteractPrompt : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SInteractPrompt) {}
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

	/** 设置提示文字；传空文字 = 隐藏 */
	void SetPrompt(const FText& InText);

private:
	TSharedPtr<class STextBlock> PromptText;
};
