// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/GhostActor.h"
#include "Kismet/GameplayStatics.h"
#include "Components/StaticMeshComponent.h"
#include "Enemy/EnemyManager.h"

// Sets default values
AGhostActor::AGhostActor()
{
	PrimaryActorTick.bCanEverTick = true;

}

void AGhostActor::BeginPlay()
{
	Super::BeginPlay();
	
	MeshComp = FindComponentByClass<UStaticMeshComponent>();
	if (!IsValid(MeshComp))
	{
		UE_LOG(LogTemp, Warning, TEXT("BoxComp is not set in GhostActor."));
		return ;
	}
	MeshComp->OnComponentBeginOverlap.AddDynamic(this, &AGhostActor::OnOverlapBegin);

	StartLocation = GetActorLocation();
	FRotator TargetRotator = (PlayerPawn->GetActorLocation() - StartLocation).Rotation();
	SetActorRotation(TargetRotator);
	TargetLocation = StartLocation + GetActorForwardVector().GetSafeNormal() * RushDistance;

	TArray<FHitResult> HitResult;
	FVector StartTrace = StartLocation;
	FVector EndTrace = StartTrace + FVector(0.0f, 0.0f, -1.0f) * 10000.0f;

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);

	bool bIsHit = GetWorld()->LineTraceMultiByChannel(HitResult, StartTrace, EndTrace, ECC_Visibility, QueryParams);
	if (!bIsHit)
	{
		UE_LOG(LogTemp, Warning, TEXT("LineTrace is null in GhostActor."));
		return ;
	}

	for (FHitResult& Hit : HitResult)
	{
		UPrimitiveComponent* HitComp = Hit.GetComponent();

		if (IsValid(HitComp) && HitComp->ComponentHasTag(TEXT("floor")))
		{
			RushAOE = GetWorld()->SpawnActor<AActor>(RushAOEClass, 
				FTransform(TargetRotator, StartLocation + FVector(0.0f, 0.0f, Hit.Location.Z)));
			RushAOE->SetActorScale3D(FVector(RushDistance / 100.0f, 1.0f, 1.0f));
		}
	}
	
	countTime = 0.0f;
	bIsRush = false;
}

void AGhostActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	countTime += DeltaTime;
	
	float Alpha = FMath::Clamp(countTime / RushTime, 0.0f, 1.0f);
	FVector NewLocation = FMath::Lerp(StartLocation, TargetLocation, Alpha);

	SetActorLocation(NewLocation);

	if (Alpha >= 1.0f)
	{
		RushAOE->Destroy();
		this->Destroy();
	}
}

void AGhostActor::OnOverlapBegin(
	UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor != this)
	{
		if (OtherComp->ComponentHasTag(TEXT("Player")))
		{
			RushAOE->Destroy();
			this->Destroy();
		}
	}
}