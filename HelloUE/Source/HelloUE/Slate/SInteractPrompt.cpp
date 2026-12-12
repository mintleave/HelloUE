#include "SInteractPrompt.h"

#include "Styling/CoreStyle.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"

void SInteractPrompt::Construct(const FArguments& InArgs)
{
	// 声明式语法：整棵树在一条表达式里搭完
	ChildSlot
	[
		SNew(SVerticalBox)

		// 用一根"弹簧"把内容推到屏幕下方
		+ SVerticalBox::Slot()
		.FillHeight(1.f)
		[
			SNew(SBox)
		]

		// 提示文字：水平居中，底部留 160px 给角色脚下
		+ SVerticalBox::Slot()
		.AutoHeight()
		.HAlign(HAlign_Center)
		.Padding(FMargin(0.f, 0.f, 0.f, 160.f))
		[
			SAssignNew(PromptText, STextBlock)
			.Font(FCoreStyle::GetDefaultFontStyle("Bold", 20))
			.ColorAndOpacity(FSlateColor(FLinearColor(1.f, 0.92f, 0.35f)))
			.ShadowOffset(FVector2D(2.f, 2.f))
			.ShadowColorAndOpacity(FLinearColor(0.f, 0.f, 0.f, 0.8f))
			.Text(FText::GetEmpty())
		]
	];

	SetVisibility(EVisibility::Collapsed);
}

void SInteractPrompt::SetPrompt(const FText& InText)
{
	if (!PromptText.IsValid())
	{
		return;
	}

	if (InText.IsEmpty())
	{
		PromptText->SetText(FText::GetEmpty());
		SetVisibility(EVisibility::Collapsed);
		return;
	}

	PromptText->SetText(InText);
	SetVisibility(EVisibility::SelfHitTestInvisible);
}
