// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/TurnMoveActor.h"
#include "Kismet/GameplayStatics.h"
#include "Components/SphereComponent.h"
#include "Enemy/EnemyManager.h"

ATurnMoveActor::ATurnMoveActor()
{
	PrimaryActorTick.bCanEverTick = true;

}

void ATurnMoveActor::SetParameters(
	const FTurnMoveAttackData& InTurnMoveAttackData,
	AActor* InTargetActor,
	float InGroundHeight
)
{
	TurnMoveAttackData = InTurnMoveAttackData;
	TargetActor = InTargetActor;
	GroundHeight = InGroundHeight;
}

void ATurnMoveActor::BeginPlay()
{
	Super::BeginPlay();

	bIsValid = true;

	//Cast<AEnemyManager>(UGameplayStatics::GetActorOfClass(GetWorld(), AEnemyManager::StaticClass()));
	EnemyManager = Cast<AEnemyManager>(GetOwner());
	if (!IsValid(EnemyManager))
	{
		UE_LOG(LogTemp, Error, TEXT("EnemyManager is null in ATurnMoveActor"));
		bIsValid = false;
		return ;
	}

	SphereComp = FindComponentByClass<USphereComponent>();
	if (IsValid(SphereComp))
	{
		SphereComp->OnComponentBeginOverlap.AddDynamic(this, &ATurnMoveActor::OnOverlapBegin);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("SphereComp is not set in ATurnMoveActor"));
		bIsValid = false;
	}

	TargetScale = FVector::One() * TurnMoveAttackData.SpawnScale;

	bIsActive = false;
}

void ATurnMoveActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bIsValid)
	{
		return ;
	}

	countTime += DeltaTime;

	if (bIsActive)
	{
		MoveTurn();
	}
	else
	{
		MoveRoll();
	}
}

void ATurnMoveActor::EnableActive()
{
	SetActorScale3D(TargetScale);
	SetActorRotation(FQuat::Identity);
	StartLocation = GetActorLocation();
	TargetLocation = TargetActor->GetActorLocation();
	countTime = 0.0f;
	bIsActive = true;
}

// 生成されたときの演出
void ATurnMoveActor::MoveRoll()
{
	float Alpha = FMath::Clamp(countTime / SpawnTime, 0.0f, 1.0f);
	FVector NewScale = FMath::Lerp(0.0f, TargetScale, Alpha);
	SetActorScale3D(NewScale);

	FRotator Rotator = GetActorRotation();
	Rotator.Roll += RollSpeed;

	if (Alpha >= 1.0f)
	{
		Rotator.Roll = 0.0f;
	}

	SetActorRotation(Rotator);
}

void ATurnMoveActor::MoveTurn()
{
	FVector CurrentLocation = GetActorLocation();

	float Alpha = FMath::Clamp(countTime / TurnMoveAttackData.MoveTime, 0.f, 1.f);

	FVector NewLocation = CalculateQuadraticBezier(
		StartLocation,					                   // 始点
		StartLocation + TurnMoveAttackData.ControlOffset,  // 中継点
		TargetLocation,                                    // 終点
		Alpha							                   // 割合
	);
	SetActorLocation(NewLocation);

	FRotator NewRotator = (NewLocation - CurrentLocation).Rotation();
	SetActorRotation(NewRotator);

	if (Alpha >= 1)
	{
		SpawnAndDestroySelf();
	}
}

void ATurnMoveActor::SpawnAndDestroySelf()
{
	FActorSpawnParameters SpawnParam;
	SpawnParam.Owner = EnemyManager;
	SpawnParam.CustomPreSpawnInitalization = [this](AActor* SpawnedActor)
		{
			SpawnedInitialize(SpawnedActor);
		};

	FVector SpawnLocation = GetActorLocation();
	SpawnLocation.Z = GroundHeight;
	GetWorld()->SpawnActor<AActor>(AttackZoneClass, FTransform(SpawnLocation), SpawnParam);

	this->Destroy();
}

void ATurnMoveActor::SpawnedInitialize(AActor* SpawnedActor)
{
	if (AAttackZone* AttackZone = Cast<AAttackZone>(SpawnedActor))
	{
		AttackZone->SetParameters(TurnMoveAttackData.AttackZoneData);
	}
}

// ベジエ曲線の公式
FVector ATurnMoveActor::CalculateQuadraticBezier(FVector P0, FVector P1, FVector P2, float T)
{
	// 2次ベジェ曲線の数式: B(t) = (1-t)^2 * P0 + 2(1-t)*t * P1 + t^2 * P2
	// 3次ベジェ曲線の数式: B(t) = (1-t)^3 * P0 + 3(1-t)^2*t * P1 + 3(1-t)^2*t * P2 + t^3 * P3
	float OneMinusT = 1.0f - T;

	FVector Term0 = (OneMinusT * OneMinusT) * P0;  // 始点
	FVector Term1 = (2.0f * OneMinusT * T) * P1;   // 中点１
	FVector Term2 = (T * T) * P2;                  // 終点

	return Term0 + Term1 + Term2;
}

void ATurnMoveActor::OnOverlapBegin(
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

			SpawnAndDestroySelf();
		}

		if (OtherActor->ActorHasTag(TEXT("Ground")))
		{
			SpawnAndDestroySelf();
		}
	}
}