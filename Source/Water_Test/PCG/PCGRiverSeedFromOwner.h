#pragma once

#include "CoreMinimal.h"
#include "Elements/Blueprint/PCGBlueprintBaseElement.h"
#include "PCGRiverSeedFromOwner.generated.h"

/**
 * PCG graph node that outputs a single seed point at the owning actor's location.
 * Place this as the first node in the river graph — no external marker actor needed.
 * The ARiverGenerator actor's position in the level becomes the river start.
 */
UCLASS(BlueprintType, Blueprintable)
class WATER_TEST_API UPCGRiverSeedFromOwner : public UPCGBlueprintBaseElement
{
	GENERATED_BODY()

public:
	virtual void Execute_Implementation(const FPCGDataCollection& Input, FPCGDataCollection& Output) override;
};
