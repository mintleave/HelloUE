#include "InteropLab.h"

#include "HelloUE.h"

AInteropLab::AInteropLab()
{
	PrimaryActorTick.bCanEverTick = false;
}

int32 AInteropLab::CppAdd(int32 A, int32 B)
{
	const int32 Result = A + B;
	UE_LOG(LogHelloUE, Warning, TEXT("[C++] CppAdd(%d, %d) = %d"), A, B, Result);
	return Result;
}

void AInteropLab::OnNativeEvent_Implementation(int32 Value)
{
	UE_LOG(LogHelloUE, Warning, TEXT("[C++ 默认实现] OnNativeEvent(%d)"), Value);
}

void AInteropLab::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogHelloUE, Warning, TEXT("===== 互操作实验 ====="));

	// ① 蓝图能调用的函数，C++ 自己当然也能调
	CppAdd(1, 2);

	// ② 蓝图专属事件：如果蓝图没实现，这次调用就是空操作（不会崩）
	UE_LOG(LogHelloUE, Warning, TEXT("调用 OnBlueprintOnlyEvent(1) —— 蓝图没实现就什么都不会发生"));
	OnBlueprintOnlyEvent(1);

	// ③ 原生事件：蓝图没覆盖就走 _Implementation
	UE_LOG(LogHelloUE, Warning, TEXT("调用 OnNativeEvent(2) —— 蓝图覆盖则走蓝图，否则走 C++ 默认"));
	OnNativeEvent(2);
}
