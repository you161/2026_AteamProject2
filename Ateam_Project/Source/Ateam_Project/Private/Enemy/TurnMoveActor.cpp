// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/TurnMoveActor.h"
#include "Kismet/GameplayStatics.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Enemy/EnemyActor.h"
#include "Enemy/AttackZone.h"
#include "Enemy/EnemyManager.h"

ATurnMoveActor::ATurnMoveActor()
{
	PrimaryActorTick.bCanEverTick = true;

}

void ATurnMoveActor::BeginPlay()
{
	Super::BeginPlay();

	EnemyManager = Cast<AEnemyManager>(UGameplayStatics::GetActorOfClass(GetWorld(), AEnemyManager::StaticClass()));
	if (!IsValid(EnemyManager))
	{
		UE_LOG(LogTemp, Error, TEXT("EnemyManager is null in ATurnMoveActor"));
	}

	SphereComp = FindComponentByClass<USphereComponent>();
	if (IsValid(SphereComp))
	{
		SphereComp->OnComponentBeginOverlap.AddDynamic(this, &ATurnMoveActor::OnOverlapBegin);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("SphereComp is not set in ATurnMoveActor"));
	}

	EnemyActor = Cast<AEnemyActor>(GetOwner());

	BaseLocation = GetActorLocation();
	StartLocation = BaseLocation;
	StartSize = GetActorScale3D();

	TurnMoveState = ETurnMoveState::Spawn;

	bIsMove = false;
	bIsValid = true;
}

void ATurnMoveActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bIsValid) return;

	countTime += DeltaTime;

	FVector Size;
	float Alpha;

	switch (TurnMoveState)
	{
	case ETurnMoveState::Spawn:
		MoveRoll();
		break;

	case ETurnMoveState::Ready:
		break;

	case ETurnMoveState::Active:
		MoveTurn(DeltaTime);

		Alpha = FMath::Clamp(countTime, 0.0f, 1.0f);
		Size.X = FMath::Lerp(0.0f, StartSize.X * MaxActorSize, Alpha);
		Size.Y = FMath::Lerp(0.0f, StartSize.X * MaxActorSize, Alpha);
		Size.Z = FMath::Lerp(0.0f, StartSize.X * MaxActorSize, Alpha);
		SetActorScale3D(Size);
		break;
	}
}

// 生成されたときの演出
void ATurnMoveActor::MoveRoll()
{
	float Alpha = FMath::Clamp(countTime / SpawnTime, 0.0f, 1.0f);
	FVector Size;
	Size.X = FMath::Lerp(0.0f, StartSize.X, Alpha);
	Size.Y = FMath::Lerp(0.0f, StartSize.Y, Alpha);
	Size.Z = FMath::Lerp(0.0f, StartSize.Z, Alpha);
	SetActorScale3D(Size);

	FRotator Rotator = GetActorRotation();
	Rotator.Roll += RollSpeed;

	if (countTime > SpawnTime)
	{
		Rotator.Roll = 0.0f;
		countTime = 0.0f;
		TurnMoveState = ETurnMoveState::Ready;
	}

	SetActorRotation(Rotator);
}

void ATurnMoveActor::MoveTurn(float DeltaTime)
{
	FVector CurrentLocation = GetActorLocation();

	float Alpha = FMath::Clamp(countTime / MoveSpeedTime, 0.f, 1.f);

	FVector NewLocation = CalculateQuadraticBezier(
		StartLocation,					// 始点
		StartLocation + ControlOffset,  // 中継点
		TargetLocation,                 // 終点
		Alpha							// 割合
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
	//マルチライントレース
	TArray<FHitResult> HitResult;
	FVector StartTrace = GetActorLocation();
	FVector EndTrace = StartTrace + TraceDistance;

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);

	bool bIsHit = GetWorld()->LineTraceMultiByChannel(HitResult, StartTrace, EndTrace, ECC_Visibility, QueryParams);
	if (!bIsHit)
	{
		UE_LOG(LogTemp, Warning, TEXT("LineTrace is null in TurnMoveActor."));
		this->Destroy();
	}

	for (FHitResult& Hit : HitResult)
	{
		UPrimitiveComponent* HitComp = Hit.GetComponent();

		if (IsValid(HitComp) && HitComp->ComponentHasTag(TEXT("floor")))
		{
			FActorSpawnParameters SpawnParams;
			SpawnParams.Owner = this;
			GetWorld()->SpawnActor<AActor>(AttackZoneClass, FTransform(FQuat::Identity, Hit.Location), SpawnParams);
		}
	}

	this->Destroy();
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

		if (OtherComp->ComponentHasTag(TEXT("floor")))
		{
			SpawnAndDestroySelf();
		}
	}
}

FVector ATurnMoveActor::GetSpawnLocation()
{
	return BaseLocation;
}

void ATurnMoveActor::MoveActive()
{
	TurnMoveState = ETurnMoveState::Active;
	if (IsValid(EnemyActor))
	{
		countTime = 0.0f;

		// EnemyActorからデータの取得
		MaxActorSize = EnemyActor->GetAttackActorSize();
		TargetLocation = EnemyActor->GetPlayerLocation();

		// 新しく向きを設定
		StartLocation = GetActorLocation();
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("EnemyActor is not set owner in TurnMoveActor."));
		bIsValid = false;
	}
}