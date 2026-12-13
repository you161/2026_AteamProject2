#include "Throwable/ThrowableLockOn.h"
#include "Kismet/GameplayStatics.h"

void FThrowableLockOn::Update(const UObject* WorldContext, const FVector& Origin, float Range, FName Tag)
{
	if (Range <= 0.0f)
	{
		Target.Reset();
		return;
	}

	const float RangeSq = FMath::Square(Range);

	//ロック中の対象が範囲内にいる間は切り替えない
	if (const AActor* Current = Target.Get())
	{
		if (FVector::DistSquared(Origin, Current->GetActorLocation()) <= RangeSq)
		{
			return;
		}
		Target.Reset();
	}

	TArray<AActor*> Candidates;
	UGameplayStatics::GetAllActorsWithTag(WorldContext, Tag, Candidates);

	AActor* Nearest = nullptr;
	float NearestDistSq = RangeSq;

	for (AActor* Candidate : Candidates)
	{
		if (!IsValid(Candidate))
		{
			continue;
		}

		const float DistSq = FVector::DistSquared(Origin, Candidate->GetActorLocation());
		if (DistSq <= NearestDistSq)
		{
			NearestDistSq = DistSq;
			Nearest = Candidate;
		}
	}

	Target = Nearest;
}