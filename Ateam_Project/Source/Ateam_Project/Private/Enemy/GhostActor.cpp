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

void AGhostActor::SetParameters(
	const FGhostAttackData& InGhostAttackData,
	AActor* InTargetActor,
	float InGroundHeight
)
{
	GhostAttackData = InGhostAttackData;
	TargetActor = InTargetActor;
	GroundHeight = InGroundHeight;
}

void AGhostActor::BeginPlay()
{
	Super::BeginPlay();

	EnemyManager = Cast<AEnemyManager>(GetOwner());
	if (!IsValid(EnemyManager))
	{
		UE_LOG(LogTemp, Warning, TEXT("EnemyManager is null in GhostActor."));
	}
	
	MeshComp = FindComponentByClass<UStaticMeshComponent>();
	if (!IsValid(MeshComp))
	{
		UE_LOG(LogTemp, Warning, TEXT("BoxComp is not set in GhostActor."));
	}
	else
	{
		MeshComp->OnComponentBeginOverlap.AddDynamic(this, &AGhostActor::OnOverlapBegin);
	}

	// 初期化
	SetActorScale3D(FVector::One() * GhostAttackData.SpawnScale);
	StartLocation = GetActorLocation();
	StartLocation.Z = TargetActor->GetActorLocation().Z;
	SetActorLocation(StartLocation);

	// AOEの生成
	FVector SpawnLocation = StartLocation;
	SpawnLocation.Z = GroundHeight;

	if (bIsDraw)
	{
		DashAOE = GetWorld()->SpawnActor<AActor>(DashAOEClass, FTransform(GetActorRotation(), SpawnLocation));
		if (IsValid(DashAOE))
		{
			// AOEのサイズを調整
			DashAOE->SetActorScale3D(FVector(GhostAttackData.MoveDistance / 100.0f, GhostAttackData.SpawnScale, 1.0f));
		}
	}

	countTime = 0.0f;
	bIsDash = false;
}

void AGhostActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!IsValid(EnemyManager) || !IsValid(MeshComp) || !IsValid(TargetActor))
	{
		return ;
	}

	countTime += DeltaTime;
	// 待機処理
	if (!bIsDash)
	{
		WaitPhase();
	}
	// 移動処理
	else
	{
		DashMovement();
	}
}

void AGhostActor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (IsValid(DashAOE))
	{
		DashAOE->Destroy();
	}

	Super::EndPlay(EndPlayReason);
}

void AGhostActor::WaitPhase()
{
	if (bIsDraw && !IsValid(DashAOE))
	{
		return;
	}

	// プレイヤー位置に正面を向かせる
	FRotator TargetRotator = (TargetActor->GetActorLocation() - GetActorLocation()).Rotation();
	SetActorRotation(TargetRotator);
	if (bIsDraw)
	{
		DashAOE->SetActorRotation(TargetRotator);
	}

	if (countTime >= GhostAttackData.InitialTime)
	{
		// 突進の目的座標
		TargetLocation = StartLocation + GetActorForwardVector().GetSafeNormal() * GhostAttackData.MoveDistance;

		countTime = 0.0f;
		bIsDash = true;
	}
}

void AGhostActor::DashMovement()
{
	float Alpha = FMath::Clamp(countTime / GhostAttackData.MoveTime, 0.0f, 1.0f);
	FVector NewLocation = FMath::Lerp(StartLocation, TargetLocation, Alpha);

	SetActorLocation(NewLocation);

	if (Alpha >= 1.0f)
	{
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
		if (!bIsDash)
		{
			return;
		}

		if (OtherComp && OtherComp->ComponentHasTag(TEXT("Player")))
		{
			if (IsValid(EnemyManager))
			{
				EnemyManager->NotifyHitPlayer(EEnemyAttackType::Normal);
			}

			this->Destroy();
		}
	}
}