#include "RiverGenerator.h"

#include "WaterSplineComponent.h"
#include "Components/BillboardComponent.h"

AProceduralRiverGenerator::AProceduralRiverGenerator()
{
	PrimaryActorTick.bCanEverTick = false;

	Billboard = CreateDefaultSubobject<UBillboardComponent>(TEXT("Billboard"));
	SetRootComponent(Billboard);
}

float AProceduralRiverGenerator::SampleHeight(FVector2D XY) const
{
	FHitResult Hit;
	FVector Start(XY.X, XY.Y, 100000.f);
	FVector End(XY.X, XY.Y, -100000.f);
	if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_WorldStatic))
	{
		return Hit.ImpactPoint.Z;
	}
	return 0.f;
}

void AProceduralRiverGenerator::Generate()
{
	if (!TargetRiver)
	{
		UE_LOG(LogTemp, Warning, TEXT("ProceduralRiverGenerator: TargetRiver is not assigned."));
		return;
	}

	UWaterSplineComponent* Spline = TargetRiver->GetWaterSpline();
	if (!Spline) return;

	FVector Current = GetActorLocation();
	Current.Z = SampleHeight(FVector2D(Current.X, Current.Y));

	TArray<FVector> Points;

	for (int32 Step = 0; Step < MaxSteps; ++Step)
	{
		Points.Add(Current);

		FVector Best = Current;
		float LowestZ = Current.Z;

		for (int32 Dir = 0; Dir < SearchDirections; ++Dir)
		{
			float Angle = (float)Dir / (float)SearchDirections * 2.f * PI;
			FVector2D CandidateXY(
				Current.X + FMath::Cos(Angle) * StepSize,
				Current.Y + FMath::Sin(Angle) * StepSize);
			float Z = SampleHeight(CandidateXY);
			if (Z < LowestZ)
			{
				LowestZ = Z;
				Best = FVector(CandidateXY.X, CandidateXY.Y, Z);
			}
		}

		if (Current.Z - Best.Z < MinDescentPerStep) break;
		Current = Best;
	}

	if (Points.Num() < 2)
	{
		UE_LOG(LogTemp, Warning, TEXT("ProceduralRiverGenerator: Trace produced fewer than 2 points — is the actor above the landscape?"));
		return;
	}

	Spline->ClearSplinePoints(false);
	for (const FVector& Pos : Points)
	{
		Spline->AddSplinePoint(Pos, ESplineCoordinateSpace::World, false);
	}
	for (int32 i = 0; i < Spline->GetNumberOfSplinePoints(); ++i)
	{
		Spline->SetSplinePointType(i, ESplinePointType::Curve, false);
	}
	Spline->UpdateSpline();

	if (UWaterBodyComponent* WaterComp = TargetRiver->GetWaterBodyComponent())
	{
		WaterComp->OnWaterBodyChanged(FOnWaterBodyChangedParams());
	}

	UE_LOG(LogTemp, Log, TEXT("ProceduralRiverGenerator: Applied %d points to river."), Points.Num());
}

void AProceduralRiverGenerator::ClearRiver()
{
	if (!TargetRiver) return;

	UWaterSplineComponent* Spline = TargetRiver->GetWaterSpline();
	if (!Spline) return;

	Spline->ClearSplinePoints(false);
	Spline->AddSplinePoint(GetActorLocation(), ESplineCoordinateSpace::World, false);
	Spline->AddSplinePoint(GetActorLocation() + FVector(500.f, 0.f, 0.f), ESplineCoordinateSpace::World, false);
	Spline->UpdateSpline();

	if (UWaterBodyComponent* WaterComp = TargetRiver->GetWaterBodyComponent())
	{
		WaterComp->OnWaterBodyChanged(FOnWaterBodyChangedParams());
	}
}
