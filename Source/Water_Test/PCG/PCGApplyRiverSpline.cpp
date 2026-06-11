#include "PCGApplyRiverSpline.h"

#include "Data/PCGPointData.h"

void UPCGApplyRiverSpline::Execute_Implementation(const FPCGDataCollection& Input, FPCGDataCollection& Output)
{
	AWaterBodyRiver* River = TargetRiver.Get();
	if (!River)
	{
		UE_LOG(LogTemp, Warning, TEXT("PCGApplyRiverSpline: TargetRiver is not set or not loaded."));
		return;
	}

	UWaterSplineComponent* Spline = River->GetWaterSpline();
	if (!Spline) return;

	TArray<FVector> Positions;
	for (const FPCGTaggedData& TaggedData : Input.TaggedData)
	{
		const UPCGPointData* PointData = Cast<UPCGPointData>(TaggedData.Data);
		if (!PointData) continue;
		for (const FPCGPoint& Pt : PointData->GetPoints())
		{
			Positions.Add(Pt.Transform.GetLocation());
		}
	}

	if (Positions.Num() < 2)
	{
		UE_LOG(LogTemp, Warning, TEXT("PCGApplyRiverSpline: Need at least 2 points to build a river spline."));
		return;
	}

	Spline->ClearSplinePoints(false);

	ESplinePointType::Type PointType = bUseCurveType
		? ESplinePointType::Curve
		: ESplinePointType::Linear;

	for (const FVector& Pos : Positions)
	{
		Spline->AddSplinePoint(Pos, ESplineCoordinateSpace::World, false);
	}

	for (int32 i = 0; i < Spline->GetNumberOfSplinePoints(); ++i)
	{
		Spline->SetSplinePointType(i, PointType, false);
	}

	Spline->UpdateSpline();
	if (UWaterBodyComponent* WaterComp = River->GetWaterBodyComponent())
	{
		WaterComp->OnWaterBodyChanged(FOnWaterBodyChangedParams());
	}

	UE_LOG(LogTemp, Log, TEXT("PCGApplyRiverSpline: Applied %d points to river."), Positions.Num());
}
