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

void AFallActor::SetParameters(
	const FFallAttackData& InFallAttackData,
	float InGroundHeight
	)
{
	FallAttackData = InFallAttackData;
	GroundHeight = InGroundHeight;
}

void AFallActor::BeginPlay()
{
	Super::BeginPlay();

	EnemyManager = Cast<AEnemyManager>(GetOwner());
	if (!IsValid(EnemyManager))
	{
		UE_LOG(LogTemp, Error, TEXT("EnemyManager is null in FallActor"));
	}

	BoxCollision = FindComponentByClass<UBoxComponent>();
	if (IsValid(BoxCollision))
	{
		BoxCollision->OnComponentBeginOverlap.AddDynamic(this, &AFallActor::OnOverlapBegin);
	}

	// 座標とサイズの初期化
	SetActorScale3D(FVector::One() * FallAttackData.SpawnScale);
	StartLocation = GetActorLocation() + FVector(0.0f, 0.0f, FallAttackData.FallHeight);
	SetActorLocation(StartLocation);

	// 影アクタの生成
	FVector SpawnLocation = GetActorLocation();
	SpawnLocation.Z = GroundHeight;
	ShadowActor = GetWorld()->SpawnActor<AActor>(ShadowClass, FTransform(SpawnLocation));

	// 影の最大サイズの取得
	FVector Scale = GetActorScale3D();
	TargetScale = FVector(Scale.X, Scale.Y, 1.0f);
	
	countTime = 0.0f;
}

void AFallActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	countTime += DeltaTime;

	// 落下処理
	float Alpha = FMath::Clamp(countTime / FallAttackData.FallTime, 0.0f, 1.0f);
	FVector NewLocation = FMath::Lerp(StartLocation, ShadowActor->GetActorLocation(), Alpha);
	SetActorLocation(NewLocation);

	// 影を大きくしていく
	FVector MaxScale = FMath::Lerp(FVector::Zero(), TargetScale, Alpha);
	if (IsValid(ShadowActor))
	{
		ShadowActor->SetActorScale3D(MaxScale);
	}

	if (Alpha >= 1.0f)
	{
		this->Destroy();
	}
}

void AFallActor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (IsValid(ShadowActor))
	{
		ShadowActor->Destroy();
	}
	ShadowActor = nullptr;

	Super::EndPlay(EndPlayReason);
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