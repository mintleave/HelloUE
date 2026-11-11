#include "HelloCounter.h"
#include "HelloUE.h"

int32 UHelloCounter::AddAndGet(int32 Delta)
{
	Count += Delta;
	return Count;
}

FString UHelloCounter::ToDisplayText() const
{
	return FString::Printf(TEXT("%s: %d"), *Label, Count);
}

void UHelloCounter::BeginDestroy()
{
	// 字符串字面量保持 ASCII：中文只在注释里，避免编码问题
	UE_LOG(LogHelloUE, Warning, TEXT("UHelloCounter '%s' destroyed by GC"), *GetName());
	Super::BeginDestroy();
}
