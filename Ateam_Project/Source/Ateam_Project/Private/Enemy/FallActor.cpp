// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/FallActor.h"
#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h"
#include "Components/BoxComponent.h"
#include "Enemy/EnemyActor.h"
#include "Enemy/EnemyManager.h"

AFallActor::AFallActor()
{
	PrimaryActorTick.bCanEverTick = true;

}

void AFallActor::BeginPlay()
{
	Super::BeginPlay();

	EnemyActor = Cast<AEnemyActor>(GetOwner());
	if (IsValid(EnemyActor))
	{
		MaxActorSize = EnemyActor->GetAttackActorSize();
		FallSpeed = EnemyActor->GetAttackMoveSpeed();
	}

	BoxCollision = FindComponentByClass<UBoxComponent>();
	if (IsValid(BoxCollision))
	{
		BoxCollision->OnComponentBeginOverlap.AddDynamic(this, &AFallActor::OnOverlapBegin);
	}

	EnemyManager = Cast<AEnemyManager>(UGameplayStatics::GetActorOfClass(GetWorld(), AEnemyManager::StaticClass()));
	if (!IsValid(EnemyManager))
	{
		UE_LOG(LogTemp, Error, TEXT("EnemyManager is null in FallActor"));
	}

	// 生成時の高さを設定
	StartLocation = GetActorLocation();
	StartLocation.Z = FallHeight;
	SetActorLocation(StartLocation);

	TargetLocation = GetActorLocation();

	countTime = 0.0f;
	bIsFalling = false;

	TArray<FHitResult> HitResult;
	FVector StartTrace = StartLocation;
	FVector EndTrace = StartTrace + (FVector(0.f, 0.f, -1.f) * 10000.0f);

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);

	// マルチライントレースの実行
	bool bIsHit = GetWorld()->LineTraceMultiByChannel(HitResult, StartTrace, EndTrace, ECC_Visibility, QueryParams);
	if (!bIsHit)
	{
		UE_LOG(LogTemp, Warning, TEXT("LineTrace is null in FallActor."));
		return ;
	}

	for (FHitResult& Hit : HitResult)
	{
		UPrimitiveComponent* HitComp = Hit.GetComponent();

		if (IsValid(HitComp) && HitComp->ComponentHasTag(TEXT("floor")))
		{
			TargetLocation.Z = Hit.Location.Z;
			TargetScale = FVector(MaxActorSize, MaxActorSize, 1.0f);
		}
	}
}

void AFallActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	countTime += DeltaTime;

	if (!bIsFalling)
	{
		TickSize();
	}
	else
	{
		Falling(DeltaTime);
	}
}

void AFallActor::TickSize()
{
	double Alpha = FMath::Clamp(countTime / WiteTime, 0.0f, 1.0f);

	double actorSize = FMath::Max(Alpha - 0.3, 0.0f) * 2.0;
	if (actorSize >= 1.0) actorSize = 1.0;
	else if (actorSize >= 0.9) actorSize = 0.9;
	else if (actorSize >= 0.8) actorSize = 0.8;
	else if (actorSize >= 0.7) actorSize = 0.7;

	SetActorScale3D(FVector(MaxActorSize, MaxActorSize, MaxActorSize) * actorSize);

	if (Alpha >= 1.0f)
	{
		ShadowActor = GetWorld()->SpawnActor<AActor>(ShadowClass, FTransform(FQuat::Identity, TargetLocation, TargetScale));
		bIsFalling = true;
		countTime = 0.0f;
	}
}

void AFallActor::Falling(const float DeltaTime)
{
	float Alpha = FMath::Clamp(countTime / FallTime, 0.0f, 1.0f);

	FVector NewLocation = FMath::Lerp(StartLocation, ShadowActor->GetActorLocation(), Alpha);
	SetActorLocation(NewLocation);

	FVector MaxScale = FMath::Lerp(FVector::Zero(), TargetScale, Alpha);
	ShadowActor->SetActorScale3D(MaxScale);

	if (Alpha >= 1.0f)
	{
		ShadowActor->Destroy();
		this->Destroy();
	}
}

UFUNCTION()
void AFallActor::OnOverlapBegin(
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
			if (IsValid(EnemyManager))
			{
				EnemyManager->NotifyHitPlayer(EEnemyAttackType::Normal);
			}

			ShadowActor->Destroy();
			Destroy();
		}
	}
}