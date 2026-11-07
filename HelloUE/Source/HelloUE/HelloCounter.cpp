#include "HelloCounter.h"

int32 UHelloCounter::AddAndGet(int32 Delta)
{
	Count += Delta;
	return Count;
}

FString UHelloCounter::ToDisplayText() const
{
	return FString::Printf(TEXT("%s: %d"), *Label, Count);
}