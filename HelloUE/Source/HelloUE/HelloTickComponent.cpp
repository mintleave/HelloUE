#include "HelloTickComponent.h"

#include "GameFramework/Actor.h"
#include "HelloUE.h"

UHelloTickComponent::UHelloTickComponent()
{
	// 组件的 Tick 默认也是关的，必须显式打开。
	// 注意这跟 Actor 的 PrimaryActorTick 是两套开关，互不影响。
	PrimaryComponentTick.bCanEverTick = true;
}

void UHelloTickComponent::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogHelloUE, Warning, TEXT("[Comp] %s BeginPlay（宿主：%s）"),
		*Label, GetOwner() ? *GetOwner()->GetName() : TEXT("?"));
}

void UHelloTickComponent::TickComponent(float DeltaTime, ELevelTick TickType,
	FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	++TotalTicks;
	AccumulatedTime += DeltaTime;

	if (AccumulatedTime >= LogInterval)
	{
		AccumulatedTime = 0.f;
		// 宿主 Actor 的 Tick 是关着的（见 AComponentLab），这里照样再跑
		UE_LOG(LogHelloUE, Warning, TEXT("[Comp] %s 已 Tick %d 次（宿主 %s）"),
			*Label, TotalTicks, GetOwner() ? *GetOwner()->GetName() : TEXT("?"));
	}
}

void UHelloTickComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	UE_LOG(LogHelloUE, Warning, TEXT("[Comp] %s EndPlay（宿主：%s）"),
		*Label, GetOwner() ? *GetOwner()->GetName() : TEXT("?"));

	Super::EndPlay(EndPlayReason);
}
