#include "DelegateLab.h"

#include "HelloUE.h"

ADelegateLab::ADelegateLab()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ADelegateLab::HandlerA(int32 Value)
{
	UE_LOG(LogHelloUE, Warning, TEXT("[A] 收到 Ping: %d"), Value);
}

void ADelegateLab::HandlerB(int32 Value)
{
	UE_LOG(LogHelloUE, Warning, TEXT("[B] 收到 Ping: %d"), Value);
}

void ADelegateLab::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogHelloUE, Warning, TEXT("===== 单播委托实验开始 ====="));

	// 1) 绑定 A
	OnPing.BindUObject(this, &ADelegateLab::HandlerA);
	UE_LOG(LogHelloUE, Warning, TEXT("绑定 A 后 IsBound=%s"), OnPing.IsBound() ? TEXT("true") : TEXT("false"));
	OnPing.ExecuteIfBound(1);

	// 2) 改绑 B：注意是"覆盖"，不是"追加"
	OnPing.BindUObject(this, &ADelegateLab::HandlerB);
	UE_LOG(LogHelloUE, Warning, TEXT("改绑 B 后 IsBound=%s"), OnPing.IsBound() ? TEXT("true") : TEXT("false"));
	OnPing.ExecuteIfBound(2);

	// 3) 解绑
	OnPing.Unbind();
	UE_LOG(LogHelloUE, Warning, TEXT("解绑后 IsBound=%s"), OnPing.IsBound() ? TEXT("true") : TEXT("false"));
	OnPing.ExecuteIfBound(3);   // ExecuteIfBound：没绑定就静默跳过；若用 Execute 会断言

	// 4) 用 Lambda 绑定：单播同样只能有一个
	OnPing.BindLambda([this](int32 Value)
	{
		UE_LOG(LogHelloUE, Warning, TEXT("[Lambda] 收到 Ping: %d (this=%s)"), Value, *GetName());
	});
	OnPing.ExecuteIfBound(4);

	UE_LOG(LogHelloUE, Warning, TEXT("===== 单播委托实验结束 ====="));
}
