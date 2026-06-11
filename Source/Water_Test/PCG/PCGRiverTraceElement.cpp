#include "PCGRiverTraceElement.h"

#include "Data/PCGPointData.h"
#include "Kismet/GameplayStatics.h"
#include "Landscape.h"

void UPCGRiverTraceElement::Execute_Implementation(const FPCGDataCollection& Input, FPCGDataCollection& Output)
{
	const UPCGPointData* SeedData = nullptr;
	for (const FPCGTaggedData& TaggedData : Input.TaggedData)
	{
		SeedData = Cast<UPCGPointData>(TaggedData.Data);
		if (SeedData && SeedData->GetPoints().Num() > 0) break;
	}

	if (!SeedData || SeedData->GetPoints().Num() == 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("PCGRiverTrace: No seed point provided. Connect a Get Actor Data node for your RiverStartMarker."));
		return;
	}

	UWorld* World = GetWorld();
	if (!World) return;

	auto SampleHeight = [&](FVector2D XY) -> float
	{
		FHitResult Hit;
		FVector Start(XY.X, XY.Y, 100000.f);
		FVector End(XY.X, XY.Y, -100000.f);
		if (World->LineTraceSingleByChannel(Hit, Start, End, ECC_WorldStatic))
		{
			return Hit.ImpactPoint.Z;
		}
		return 0.f;
	};

	FVector CurrentPos = SeedData->GetPoints()[0].Transform.GetLocation();
	CurrentPos.Z = SampleHeight(FVector2D(CurrentPos.X, CurrentPos.Y));

	UPCGPointData* OutData = NewObject<UPCGPointData>();
	TArray<FPCGPoint> OutPoints;

	for (int32 Step = 0; Step < MaxSteps; ++Step)
	{
		FPCGPoint Pt;
		Pt.Transform.SetLocation(CurrentPos);
		OutPoints.Add(Pt);

		FVector BestPos = CurrentPos;
		float LowestZ = CurrentPos.Z;

		for (int32 Dir = 0; Dir < SearchDirections; ++Dir)
		{
			float Angle = (float)Dir / (float)SearchDirections * 2.f * PI;
			FVector2D CandidateXY(
				CurrentPos.X + FMath::Cos(Angle) * StepSize,
				CurrentPos.Y + FMath::Sin(Angle) * StepSize);
			float CandidateZ = SampleHeight(CandidateXY);

			if (CandidateZ < LowestZ)
			{
				LowestZ = CandidateZ;
				BestPos = FVector(CandidateXY.X, CandidateXY.Y, CandidateZ);
			}
		}

		if (CurrentPos.Z - BestPos.Z < MinDescentPerStep)
		{
			break;
		}

		CurrentPos = BestPos;
	}

	OutData->SetPoints(OutPoints);
	FPCGTaggedData& OutTagged = Output.TaggedData.AddDefaulted_GetRef();
	OutTagged.Data = OutData;
}
