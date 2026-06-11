#include "PCGRiverSeedFromOwner.h"

#include "PCGComponent.h"
#include "Data/PCGPointData.h"

void UPCGRiverSeedFromOwner::Execute_Implementation(const FPCGDataCollection& Input, FPCGDataCollection& Output)
{
	FPCGContext* Context = ResolveContext();
	if (!Context || !Context->ExecutionSource.IsValid())
	{
		UE_LOG(LogTemp, Warning, TEXT("PCGRiverSeedFromOwner: Could not resolve PCG context or execution source."));
		return;
	}

	UPCGComponent* PCGComp = Cast<UPCGComponent>(Context->ExecutionSource.GetObject());
	AActor* OwnerActor = PCGComp ? PCGComp->GetOwner() : nullptr;
	if (!OwnerActor)
	{
		UE_LOG(LogTemp, Warning, TEXT("PCGRiverSeedFromOwner: PCG component has no owning actor."));
		return;
	}

	UPCGPointData* OutData = NewObject<UPCGPointData>();
	TArray<FPCGPoint> Points;

	FPCGPoint SeedPoint;
	SeedPoint.Transform.SetLocation(OwnerActor->GetActorLocation());
	Points.Add(SeedPoint);

	OutData->SetPoints(Points);
	FPCGTaggedData& OutTagged = Output.TaggedData.AddDefaulted_GetRef();
	OutTagged.Data = OutData;
}
