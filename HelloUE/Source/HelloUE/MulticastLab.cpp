#include "MulticastLab.h"

#include "PingListener.h"
#include "HelloUE.h"
#include "TimerManager.h"
#include "UObject/UObjectGlobals.h"
#include "UObject/GarbageCollection.h"

AMulticastLab::AMulticastLab()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AMulticastLab::BeginPlay()
{
	Super::BeginPlay();

	// A：被 UPROPERTY 保存，活到关卡结束
	ListenerA = NewObject<UPingListener>(this);

	// B：只被委托的弱引用握着，GC 之后会消失
	//UPingListener* TempListener = NewObject<UPingListener>(this);
	ListenerB = NewObject<UPingListener>(this);

	OnPing.AddUObject(ListenerA, &UPingListener::HandlePing);
	//OnPing.AddUObject(TempListener, &UPingListener::HandlePing);
	OnPing.AddUObject(ListenerB, &UPingListener::HandlePing);

	LambdaHandle = OnPing.AddLambda([](int32 Value)
	{
		UE_LOG(LogHelloUE, Warning, TEXT("[Lambda] 收到 Ping %d"), Value);
	});

	UE_LOG(LogHelloUE, Warning, TEXT("===== 多播委托实验 ===== 广播 #1（A / B / Lambda 都在）"));
	OnPing.Broadcast(1);

	GetWorldTimerManager().SetTimer(StepTimer, this, &AMulticastLab::StepGCAndBroadcast, 3.f, false);
}

void AMulticastLab::StepGCAndBroadcast()
{
	UE_LOG(LogHelloUE, Warning, TEXT("----- 强制 GC：B 没有 UPROPERTY 引用，应被回收 -----"));
	CollectGarbage(GARBAGE_COLLECTION_KEEPFLAGS);

	UE_LOG(LogHelloUE, Warning, TEXT("广播前 IsBound=%s（注意：失效的绑定仍然占着位置）"),
		OnPing.IsBound() ? TEXT("true") : TEXT("false"));

	UE_LOG(LogHelloUE, Warning, TEXT("广播 #2（B 已死，应被自动跳过）"));
	OnPing.Broadcast(2);

	GetWorldTimerManager().SetTimer(StepTimer, this, &AMulticastLab::StepRemoveAndBroadcast, 2.f, false);
}

void AMulticastLab::StepRemoveAndBroadcast()
{
	OnPing.Remove(LambdaHandle);

	UE_LOG(LogHelloUE, Warning, TEXT("广播 #3（Lambda 已按句柄移除，只剩 A）"));
	OnPing.Broadcast(3);
}
