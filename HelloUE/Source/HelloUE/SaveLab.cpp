#include "SaveLab.h"

#include "HelloSaveGame.h"
#include "HelloUE.h"
#include "Kismet/GameplayStatics.h"

ASaveLab::ASaveLab()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ASaveLab::BeginPlay()
{
	Super::BeginPlay();

	UHelloSaveGame* Loaded = Cast<UHelloSaveGame>(UGameplayStatics::LoadGameFromSlot(SlotName, 0));

	if (Loaded == nullptr)
	{
		UE_LOG(LogHelloUE, Warning, TEXT("[Save] slot '%s' is empty, creating a new one"), *SlotName);

		// Outer 用 transient package：它是纯运行时对象，不该被序列化进任何资产
		UHelloSaveGame* NewSave = NewObject<UHelloSaveGame>(GetTransientPackage());
		NewSave->Difficulty = 3;
		NewSave->PlayerName = TEXT("Zack");
		NewSave->TempValue = 99;

		const bool bSaved = UGameplayStatics::SaveGameToSlot(NewSave, SlotName, 0);

		UE_LOG(LogHelloUE, Warning, TEXT("[Save] wrote: Difficulty=%d Name=%s TempValue=%d (ok=%s)"),
			NewSave->Difficulty, *NewSave->PlayerName, NewSave->TempValue,
			bSaved ? TEXT("yes") : TEXT("no"));
	}
	else
	{
		UE_LOG(LogHelloUE, Warning, TEXT("[Save] loaded: Difficulty=%d Name=%s TempValue=%d"),
			Loaded->Difficulty, *Loaded->PlayerName, Loaded->TempValue);
	}
}
