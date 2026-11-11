#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RotatorComponent.h"
#include "SpinningCube.generated.h"

UCLASS()
class HELLOUE_API ASpinningCube : public AActor
{
	GENERATED_BODY()

public:
	ASpinningCube();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hello")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hello")
	TObjectPtr<UStaticMeshComponent> Mesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hello")
	FVector BaseLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hello")
	float BobAmplitude = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hello")
	float BobSpeed = 2.f;

	UPROPERTY(VisibleAnywhere, Category = "Hello")
	TObjectPtr<URotatorComponent> Rotator;
};
