#include "CdoLab.h"

#include "HelloUE.h"

ACdoLab::ACdoLab()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ACdoLab::BeginPlay()
{
	Super::BeginPlay();

	// 本实例所属的类的 CDO（如果是蓝图实例，这里就是蓝图子类的 CDO）
	const ACdoLab* ThisClassCDO = GetClass()->GetDefaultObject<ACdoLab>();

	// 原生 C++ 类 ACdoLab 自己的 CDO
	const ACdoLab* NativeCDO = ACdoLab::StaticClass()->GetDefaultObject<ACdoLab>();

	UE_LOG(LogHelloUE, Warning,
		TEXT("[CDO] class=%s | instance=%d | thisClassCDO=%d | nativeCDO=%d"),
		*GetClass()->GetName(),
		DefaultValue,
		ThisClassCDO ? ThisClassCDO->DefaultValue : -1,
		NativeCDO ? NativeCDO->DefaultValue : -1);
}
