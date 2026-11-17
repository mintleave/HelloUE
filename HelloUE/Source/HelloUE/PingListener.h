#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "PingListener.generated.h"

/** 一个极简的监听者，用来观察绑定生命周期 */
UCLASS()
class HELLOUE_API UPingListener : public UObject
{
	GENERATED_BODY()

public:
	void HandlePing(int32 Value)
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] 收到 Ping %d"), *GetName(), Value);
	}
};
