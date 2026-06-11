#pragma once

#include "CoreMinimal.h"
#include "Elements/Blueprint/PCGBlueprintBaseElement.h"
#include "WaterBodyRiverActor.h"
#include "WaterSplineComponent.h"
#include "WaterBodyComponent.h"
#include "PCGApplyRiverSpline.generated.h"

/**
 * PCG graph node that takes an ordered set of points and applies them as
 * spline control points on a target AWaterBodyRiver actor.
 *
 * Assign TargetRiver in the node's Details panel, or subclass in Blueprint
 * to expose it as a graph-level parameter.
 */
UCLASS(BlueprintType, Blueprintable)
class WATER_TEST_API UPCGApplyRiverSpline : public UPCGBlueprintBaseElement
{
	GENERATED_BODY()

public:
	// The river actor in the level whose spline will be driven by the input points
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="River Spline")
	TSoftObjectPtr<AWaterBodyRiver> TargetRiver;

	// Smooth curved spline vs straight linear segments
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="River Spline")
	bool bUseCurveType = true;

	virtual void Execute_Implementation(const FPCGDataCollection& Input, FPCGDataCollection& Output) override;
};
