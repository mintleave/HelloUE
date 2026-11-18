#include "DynamicDelegateLab.h"

#include "HelloUE.h"
#include "TimerManager.h"

ADynamicDelegateLab::ADynamicDelegateLab()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ADynamicDelegateLab::OnPingCpp(int32 Value)
{
	UE_LOG(LogHelloUE, Warning, TEXT("[C++ 订阅者] 收到动态委托广播: %d"), Value);
}

void ADynamicDelegateLab::BeginPlay()
{
	Super::BeginPlay();

	// C++ 侧订阅：注意 AddDynamic 只能用 UFUNCTION 标记的成员函数
	OnPingDynamic.AddDynamic(this, &ADynamicDelegateLab::OnPingCpp);

	UE_LOG(LogHelloUE, Warning, TEXT("===== 动态委托实验：每秒广播一次，共 %d 次 ====="), BroadcastCount);

	GetWorldTimerManager().SetTimer(TimerHandle, this, &ADynamicDelegateLab::TimerBroadcast, 1.f, true);
}

void ADynamicDelegateLab::TimerBroadcast()
{
	++BroadcastIndex;

	UE_LOG(LogHelloUE, Warning, TEXT("C++ 广播 OnPingDynamic(%d)"), BroadcastIndex);
	OnPingDynamic.Broadcast(BroadcastIndex);

	if (BroadcastIndex >= BroadcastCount)
	{
		GetWorldTimerManager().ClearTimer(TimerHandle);
	}
}
