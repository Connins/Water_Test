#pragma once

#include "CoreMinimal.h"
#include "Elements/Blueprint/PCGBlueprintBaseElement.h"
#include "PCGRiverTraceElement.generated.h"

/**
 * PCG graph node that traces a river path downhill from a seed point.
 * Feed it a single point (e.g. from a placed RiverStartMarker actor) and it
 * outputs an ordered chain of points following the steepest descent on the
 * landscape heightmap.
 *
 * Subclass in Blueprint to tweak properties per river without recompiling.
 */
UCLASS(BlueprintType, Blueprintable)
class WATER_TEST_API UPCGRiverTraceElement : public UPCGBlueprintBaseElement
{
	GENERATED_BODY()

public:
	// Distance between each sampled step along the river path (cm)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="River Trace")
	float StepSize = 200.f;

	// Maximum number of steps before the trace stops
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="River Trace")
	int32 MaxSteps = 200;

	// Number of directions sampled around each step when finding steepest descent
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="River Trace")
	int32 SearchDirections = 16;

	// Stop tracing if height drop per step falls below this (cm) — prevents flat loops
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="River Trace")
	float MinDescentPerStep = 1.f;

	virtual void Execute_Implementation(const FPCGDataCollection& Input, FPCGDataCollection& Output) override;
};
