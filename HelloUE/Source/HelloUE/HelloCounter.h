#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "HelloCounter.generated.h"

UCLASS(BlueprintType)
class HELLOUE_API UHelloCounter : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hello")
	int32 Count = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hello")
	FString Label = TEXT("Counter");

	UFUNCTION(BlueprintCallable, Category = "Hello")
	int32 AddAndGet(int32 Delta);

	UFUNCTION(BlueprintPure, Category = "Hello")
	FString ToDisplayText() const;

	virtual void BeginDestroy() override;
};