#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WaterBodyRiverActor.h"
#include "WaterBodyComponent.h"
#include "RiverGenerator.generated.h"

class UBillboardComponent;

/**
 * Place this actor on the landscape where you want the river to start.
 * Assign TargetRiver in Details, then click Generate.
 */
UCLASS()
class WATER_TEST_API AProceduralRiverGenerator : public AActor
{
	GENERATED_BODY()

public:
	AProceduralRiverGenerator();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="River")
	TObjectPtr<AWaterBodyRiver> TargetRiver;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="River")
	float StepSize = 200.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="River")
	int32 MaxSteps = 200;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="River")
	int32 SearchDirections = 16;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="River")
	float MinDescentPerStep = 1.f;

	UFUNCTION(CallInEditor, Category="River")
	void Generate();

	UFUNCTION(CallInEditor, Category="River")
	void ClearRiver();

private:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UBillboardComponent> Billboard;

	float SampleHeight(FVector2D XY) const;
};
