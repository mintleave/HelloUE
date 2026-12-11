#include "HelloHUDWidget.h"

#include "Components/TextBlock.h"
#include "HelloUE.h"

void UHelloHUDWidget::NativeConstruct()
{
	Super::NativeConstruct();

	// 走到这里说明 BindWidget 成功：两个指针要么有效，要么蓝图编译期就已经报错了
	UE_LOG(LogHelloUE, Warning, TEXT("[UI] HUD NativeConstruct：ScoreText=%s ProgressText=%s"),
		ScoreText ? TEXT("有效") : TEXT("空"),
		ProgressText ? TEXT("有效") : TEXT("空"));

	SetScoreText(0);
	SetProgressText(0, 0);
}

void UHelloHUDWidget::SetScoreText(int32 NewScore)
{
	if (ScoreText == nullptr)
	{
		return;
	}

	ScoreText->SetText(FText::FromString(FString::Printf(TEXT("分数：%d"), NewScore)));
}

void UHelloHUDWidget::SetProgressText(int32 Current, int32 Target)
{
	if (ProgressText == nullptr)
	{
		return;
	}

	ProgressText->SetText(FText::FromString(FString::Printf(TEXT("收集：%d / %d"), Current, Target)));
}
