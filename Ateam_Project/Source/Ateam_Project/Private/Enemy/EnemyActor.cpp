// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/EnemyActor.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Components/SphereComponent.h"
#include "Component/DamageFlashComponent.h"
#include "Sound/SEManager.h"
#include "Enemy/EnemyManager.h"
#include "Health/HealthManager.h"

namespace
{
	//個数に対応する敵ダメージSE。範囲外は最後の要素を使う
	const ESEType EnemyDamageSEs[] =
	{
		ESEType::EnemyDamage,
		ESEType::EnemyDamage2,
		ESEType::EnemyDamage3,
	};
}

AEnemyActor::AEnemyActor()
{
	PrimaryActorTick.bCanEverTick = true;

}

void AEnemyActor::BeginPlay()
{
	Super::BeginPlay();

	bIsValid = true;

	EnemyManager = Cast<AEnemyManager>(UGameplayStatics::GetActorOfClass(GetWorld(), AEnemyManager::StaticClass()));
	if (!IsValid(EnemyManager))
	{
		UE_LOG(LogTemp, Warning, TEXT("EnemyManager is null in EnemyActor."));
		bIsValid = false;
	}

	if (!IsValid(PlayerPawn))
	{
		UE_LOG(LogTemp, Warning, TEXT("PlayerPawn is not set in EnemyActor."));
		bIsValid = false;
	}

	// 当たり判定を設定
	SphereComp = FindComponentByClass<USphereComponent>();
	if (IsValid(SphereComp))
	{
		SphereComp->OnComponentBeginOverlap.AddDynamic(this, &AEnemyActor::OnOverlapBegin);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("SphereComp is not found in EnemyActor."));
	}

	//点滅させる処理を取得
	DamageFlashComponent = FindComponentByClass<UDamageFlashComponent>();

	if (IsValid(HealthManager))
	{
		//ダメージ通知を受け取るよう登録する
		HealthManager->OnDamaged.AddUObject(this, &AEnemyActor::OnDamaged);
	}

	StartLocation = GetActorLocation();
	countTime = 0.0f;
	bIsRight = false;
}

void AEnemyActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// アタッチがされていなければ実行しない
	if (!bIsValid)
	{
		return ;
	}

	countTime += MoveSpeedTime * DeltaTime;

	// 横8の字の移動処理
	FVector NewLocation = StartLocation;

	float AngleY = FMath::Sin(countTime);
	float AngleZ = FMath::Sin(countTime * 2.0f);

	NewLocation.Y = StartLocation.Y + MaxLeftRight * AngleY;
	NewLocation.Z = StartLocation.Z + MaxUpDown * AngleZ;

	SetActorLocation(NewLocation);
}

void AEnemyActor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	//登録を解除する
	if (IsValid(HealthManager))
	{
		HealthManager->OnDamaged.RemoveAll(this);
	}

	Super::EndPlay(EndPlayReason);
}

//ダメージを受けた時の処理
void AEnemyActor::OnDamaged(ECharacterType DamagedType)
{
	if (DamagedType != ECharacterType::Enemy)
	{
		return;
	}

	OnEnemyDamaged.Broadcast();

	if (IsValid(DamageFlashComponent))
	{
		DamageFlashComponent->PlayFlash();
	}

	if (IsValid(SEManager))
	{
		SEManager->PlaySE(EnemyDamageSEs[0]);
	}
}

void AEnemyActor::OnOverlapBegin(
	UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor != this)
	{
		
	}
}