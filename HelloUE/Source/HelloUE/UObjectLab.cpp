#include "UObjectLab.h"

#include "HelloCounter.h"
#include "HelloUE.h"
#include "TimerManager.h"
#include "UObject/UObjectGlobals.h"
#include "UObject/GarbageCollection.h"

AUObjectLab::AUObjectLab()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AUObjectLab::BeginPlay()
{
	Super::BeginPlay();

	// 1) 强引用：存进 UPROPERTY，GC 会沿着这条边找到它
	StrongRef = NewObject<UHelloCounter>(GetTransientPackage());
	StrongRef->Label = TEXT("Strong");
	UE_LOG(LogHelloUE, Warning, TEXT("[GCLab] Strong path: %s"), *StrongRef->GetPathName());

	// 2) 弱引用：只留 TWeakObjectPtr，不做任何 GC 登记
	UHelloCounter* Temp = NewObject<UHelloCounter>(this, TEXT("MyCount"));

	UHelloCounter* Found = FindObject<UHelloCounter>(this, TEXT("MyCount"));
	UE_LOG(LogHelloUE, Warning, TEXT("[GCLab] FindObject -> %s"), Found ? TEXT("FOUND") : TEXT("null"));
	
	Temp->Label = TEXT("Weak");
	WeakRef = Temp;
	UE_LOG(LogHelloUE, Warning, TEXT("[GCLab] Weak   path: %s"), *Temp->GetPathName());

	UE_LOG(LogHelloUE, Warning, TEXT("[GCLab] created two UHelloCounter: Strong / Weak; GC in 3s"));

	GetWorldTimerManager().SetTimer(GCTimerHandle, this, &AUObjectLab::RunGCAndReport, 3.f, false);
}

void AUObjectLab::RunGCAndReport()
{
	UE_LOG(LogHelloUE, Warning, TEXT("[GCLab] ===== force garbage collection ====="));
	CollectGarbage(GARBAGE_COLLECTION_KEEPFLAGS);

	UE_LOG(LogHelloUE, Warning, TEXT("[GCLab] Strong alive? %s"),
		IsValid(StrongRef) ? TEXT("YES") : TEXT("NO"));
	UE_LOG(LogHelloUE, Warning, TEXT("[GCLab] Weak   alive? %s"),
		WeakRef.IsValid() ? TEXT("YES") : TEXT("NO"));
}
