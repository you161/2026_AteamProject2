// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/AttackZone.h"
#include "Kismet/GameplayStatics.h"
#include "Components/SphereComponent.h"
#include "Enemy/EnemyActor.h"
#include "Enemy/EnemyManager.h"

AAttackZone::AAttackZone()
{
	PrimaryActorTick.bCanEverTick = true;
	
}

void AAttackZone::SetParameters(const FAttackZoneData& InAttackZoneData)
{
	AttackZoneData = InAttackZoneData;
}

void AAttackZone::BeginPlay()
{
	Super::BeginPlay();

	EnemyManager = Cast<AEnemyManager>(GetOwner());
	if (!IsValid(EnemyManager))
	{
		UE_LOG(LogTemp, Warning, TEXT("EnemyManager is null in AttackZone."));
	}

	SphereComp = FindComponentByClass<USphereComponent>();
	if (IsValid(SphereComp))
	{
		SphereComp->OnComponentBeginOverlap.AddDynamic(this, &AAttackZone::OnOverlapBegin);
		SphereComp->OnComponentEndOverlap.AddDynamic(this, &AAttackZone::OnOverlapEnd);
	}

	MaxActorSize = FVector(AttackZoneData.ZoneSize, AttackZoneData.ZoneSize, 1.0f);
	MaxSphereRadius = SphereComp->GetScaledSphereRadius() * AttackZoneData.ZoneSize;

	SetActorScale3D(FVector::Zero());
	SphereComp->SetRelativeScale3D(FVector::Zero());
			
	// 設定サイズまで拡大
	GetWorld()->GetTimerManager().SetTimer(SizeTimerHandle, this, &AAttackZone::ExpandZone, 0.01f, true);
}

void AAttackZone::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	countTime += DeltaTime;

	if (countTime >= AttackZoneData.Duration)
	{
		this->Destroy();
	}
}

void AAttackZone::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UWorld* World = GetWorld())
	{
		FTimerManager& TimerManager = World->GetTimerManager();
		TimerManager.ClearTimer(SizeTimerHandle);
		TimerManager.ClearTimer(DamageTimerHandle);
	}

	Super::EndPlay(EndPlayReason);
}

void AAttackZone::ExpandZone()
{
	countTime += 0.01f;

	float Alpha = FMath::Clamp(countTime / SetTime, 0.0f, 1.0f);

	FVector NewActorScale = FMath::Lerp(0.0f, MaxActorSize, Alpha);
	float NewSphereRadius = FMath::Lerp(0.0f, MaxSphereRadius, Alpha);

	SetActorScale3D(NewActorScale);
	SphereComp->SetSphereRadius(NewSphereRadius);

	if (Alpha >= 1.0f)
	{
		GetWorld()->GetTimerManager().ClearTimer(SizeTimerHandle);
		countTime = 0.0f;
	}
}

void AAttackZone::ApplyZoneDamage()
{
	if (IsValid(EnemyManager))
	{
		EnemyManager->NotifyHitPlayer(EEnemyAttackType::Normal);
	}
}

void AAttackZone::OnOverlapBegin(
	UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepRsult
)
{
	if (OtherActor && OtherActor != this)
	{
		if (OtherComp && OtherComp->ComponentHasTag(TEXT("Player")))
		{
			ApplyZoneDamage();

			GetWorld()->GetTimerManager().SetTimer(DamageTimerHandle, this, &AAttackZone::ApplyZoneDamage, AttackZoneData.DamageInterval, true);
		}
	}
}

void AAttackZone::OnOverlapEnd(
	UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex)
{
	if (OtherActor && OtherActor != this)
	{
		if (OtherComp && OtherComp->ComponentHasTag(TEXT("Player")))
		{
			GetWorld()->GetTimerManager().ClearTimer(DamageTimerHandle);
		}
	}
}