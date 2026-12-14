// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/AttackZone.h"
#include "Kismet/GameplayStatics.h"
#include "Components/SphereComponent.h"
#include "Enemy/EnemyActor.h"
#include "Enemy/EnemyManager.h"

AAttackZone::AAttackZone()
{
	PrimaryActorTick.bCanEverTick = false;

}

void AAttackZone::BeginPlay()
{
	Super::BeginPlay();

	EnemyManager = Cast<AEnemyManager>(UGameplayStatics::GetActorOfClass(GetWorld(), AEnemyManager::StaticClass()));
	if (!IsValid(EnemyManager))
	{
		UE_LOG(LogTemp, Warning, TEXT("EnemyManager is null in AttackZone."));
		return ;
	}

	SphereComp = FindComponentByClass<USphereComponent>();
	if (IsValid(SphereComp))
	{
		SphereComp->OnComponentBeginOverlap.AddDynamic(this, &AAttackZone::OnOverlapBegin);
		SphereComp->OnComponentEndOverlap.AddDynamic(this, &AAttackZone::OnOverlapEnd);
	}

	bIsHitPlayer = false;

	// 生成元を取得
	TObjectPtr<AEnemyActor> EnemyActor = Cast<AEnemyActor>(GetOwner());
	// 攻撃情報の取得
	if (!IsValid(EnemyActor))
	{
		UE_LOG(LogTemp, Warning, TEXT("EnemyActor is not set owner in AttackZone."));
		return;
	}
	ZoneSize = EnemyActor->GetAttackZoneSize();
	MaxActorSize = FVector(ZoneSize, ZoneSize, 1.0f);
	MaxSphereRadius = SphereComp->GetScaledSphereRadius() * ZoneSize;
	
	SphereComp->SetRelativeScale3D(FVector::Zero());
			
	// 設定サイズまで拡大
	GetWorld()->GetTimerManager().SetTimer(SizeTimerHandle, this, &AAttackZone::TickZone, 0.01f, true);
}

void AAttackZone::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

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

void AAttackZone::TickZone()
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
	}
}

void AAttackZone::TickDamage()
{
	EnemyManager->NotifyHitPlayer(EEnemyAttackType::Normal);
}

void AAttackZone::OnOverlapBegin(
	UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepRsult)
{
	if (OtherActor && OtherActor != this)
	{
		if (OtherComp && OtherComp->ComponentHasTag(TEXT("Player")))
		{
			GetWorld()->GetTimerManager().SetTimer(DamageTimerHandle, this, &AAttackZone::TickDamage, DamageInterval, true);
			//bIsHitPlayer = true;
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
			//bIsHitPlayer = false;
		}
	}
}

bool AAttackZone::GetIsHitPlayer()
{
	return bIsHitPlayer;
}