// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/TurnMoveManager.h"
#include "Enemy/EnemyManager.h"

ATurnMoveManager::ATurnMoveManager()
{
	PrimaryActorTick.bCanEverTick = true;

}

void ATurnMoveManager::SetParameters(
	const FTurnMoveManagerData& InTurnMoveManagerData,
	AActor* InCenterActor,
	AActor* InTargetActor,
	float InGroundHeight
)
{
	TurnMoveManagerData = InTurnMoveManagerData;
	CenterActor = InCenterActor;
	TargetActor = InTargetActor;
	GroundHeight = InGroundHeight;
}

void ATurnMoveManager::BeginPlay()
{
	Super::BeginPlay();

	if (!IsValid(TurnMoveActorClass))
	{
		UE_LOG(LogTemp, Warning, TEXT("TurnMoveActorClass is not set in TurnMoveManager."));
		return;
	}

	EnemyManager = Cast<AEnemyManager>(GetOwner());
	if (!IsValid(EnemyManager))
	{
		UE_LOG(LogTemp, Warning, TEXT("EnemyManager is null in TurnMoveManager."));
		return ;
	}

	// サイズの半径分外側に出す
	FVector OffsetDir = TurnMoveManagerData.RotatedOffset.GetSafeNormal();
	float Radius = TurnMoveManagerData.TurnMoveAttackData.SpawnScale * 50.0f;
	TurnMoveManagerData.RotatedOffset += OffsetDir * Radius;
	
	// 生成の設定
	FActorSpawnParameters SpawnParam;
	SpawnParam.Owner = EnemyManager;
	SpawnParam.CustomPreSpawnInitalization = [this](AActor* SpawnedActor)
		{
			SpawnedInitialize(SpawnedActor);
		};

	// 攻撃を生成
	for (int32 index = 0; index < TurnMoveManagerData.SpawnCount; ++index)
	{
		float Alpha = FMath::Clamp(static_cast<float>(TurnMoveArray.Num()) / TurnMoveManagerData.SpawnCount, 0.0f, 1.0f);
		FVector SpawnLocation = CenterActor->GetActorLocation() + TurnMoveManagerData.RotatedOffset.RotateAngleAxis(360 * Alpha, FVector::UpVector);

		AActor* SpawnActor = GetWorld()->SpawnActor<AActor>(TurnMoveActorClass, FTransform(SpawnLocation), SpawnParam);
		TurnMoveArray.Emplace(SpawnActor, 360 * Alpha);
		SpawnedChildren.Add(SpawnActor);
	}

	PrevAngle = 0.0f;
	RotatedCount = 0;
	countTime = 0.0f;
	bIsActive = false;
}

void ATurnMoveManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	countTime += DeltaTime;

	if (!IsValid(EnemyManager) || !IsValid(CenterActor) || !IsValid(TargetActor))
	{
		return ;
	}

	if (!bIsActive)
	{
		if (countTime >= TurnMoveManagerData.SpawnInterval)
		{
			countTime = 0.0f;
			bIsActive = true;
		}
	}
	
	OrbitingActors();
}

void ATurnMoveManager::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	for (AActor* Child : SpawnedChildren)
	{
		if (IsValid(Child))
		{
			Child->Destroy();
		}
	}
	SpawnedChildren.Empty();

	Super::EndPlay(EndPlayReason);
}

void ATurnMoveManager::SpawnedInitialize(AActor* SpawnedActor)
{
	if (ATurnMoveActor* TurnMoveActor = Cast<ATurnMoveActor>(SpawnedActor))
	{
		TurnMoveActor->SetParameters(TurnMoveManagerData.TurnMoveAttackData, TargetActor, GroundHeight);
	}
}

void ATurnMoveManager::OrbitingActors()
{
	FVector CenterLocation = CenterActor->GetActorLocation();
	float Alpha = bIsActive ? FMath::Clamp(countTime / TurnMoveManagerData.RotateTime, 0.0f, 1.0f) : 0.0f;

	// 現在の累積回転角（待機中は 0）
	const float CurrentAngle = bIsActive ? (RotatedCount * 360.0f + 360.0f * Alpha) : 0.0f;

	for (int32 i = TurnMoveArray.Num() - 1; i >= 0; --i)
	{
		AActor* Actor = TurnMoveArray[i].Key;
		const float StartAngle = TurnMoveArray[i].Value;

		// 生成に失敗していれば削除
		if (!IsValid(Actor))
		{
			TurnMoveArray.RemoveAt(i);
			continue;
		}

		// 周回させる
		float TotalAngle = CurrentAngle + StartAngle;
		const FVector NewLocation = CenterLocation + TurnMoveManagerData.RotatedOffset.RotateAngleAxis(TotalAngle, FVector::UpVector);
		Actor->SetActorLocation(NewLocation);

		// 前フレームから今フレームにかけて 0度（360度の倍数）を跨いだか
		const float PrevTotalAngle = PrevAngle + StartAngle;
		const bool bCrossedZero =
			FMath::FloorToInt(PrevTotalAngle / 360.0f) < FMath::FloorToInt(TotalAngle / 360.0f);

		// 指定周回数に達したあと、0度を通過した順に1つずつ有効化
		if (RotatedCount >= TurnMoveManagerData.LoopCount && bCrossedZero)
		{
			if (ATurnMoveActor* TurnMoveActor = Cast<ATurnMoveActor>(Actor))
			{
				TurnMoveActor->EnableActive();
				TurnMoveArray.RemoveAt(i);
			}
		}
	}

	if (Alpha >= 1)
	{
		++RotatedCount;
		countTime = 0.0f;
		PrevAngle = RotatedCount * 360.0f;
	}
	else
	{
		PrevAngle = CurrentAngle;
	}
}