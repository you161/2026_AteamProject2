// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/EnemyActor.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Components/BoxComponent.h"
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

	// 部位ごとの当たり判定を設定
	SetBoxCollision();

	//点滅させる処理を取得
	DamageFlashComponent = FindComponentByClass<UDamageFlashComponent>();

	if (IsValid(HealthManager))
	{
		//ダメージ通知を受け取るよう登録する
		HealthManager->OnDamaged.AddUObject(this, &AEnemyActor::OnDamaged);
	}
}

void AEnemyActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// アタッチがされていなければ実行しない
	if (!bIsValid)
	{
		return ;
	}
}

void AEnemyActor::SetBoxCollision()
{
	TArray<UBoxComponent*> BoxComp;
	GetComponents<UBoxComponent>(BoxComp);
	for (UBoxComponent* Comp : BoxComp)
	{
		if (Comp && Comp->ComponentHasTag(FName("Head")))
		{
			HeadCollision = Comp;
		}
		if (Comp && Comp->ComponentHasTag(FName("Body")))
		{
			BodyCollision = Comp;
		}
		if (Comp && Comp->ComponentHasTag(FName("Leg")))
		{
			LegCollision = Comp;
		}
	}

	if (!IsValid(HeadCollision))
	{
		UE_LOG(LogTemp, Warning, TEXT("HeadCollision is not set in EnemyActor"));
		bIsValid = false;
	}

	if (!IsValid(BodyCollision))
	{
		UE_LOG(LogTemp, Warning, TEXT("BodyCollision is not set in EnemyActor"));
		bIsValid = false;
	}

	if (!IsValid(LegCollision))
	{
		UE_LOG(LogTemp, Warning, TEXT("LegCollision is not set in EnemyActor"));
		bIsValid = false;
	}

	if (!bIsValid)
	{
		HeadCollision->OnComponentBeginOverlap.AddDynamic(this, &AEnemyActor::OnOverlapBegin);
		BodyCollision->OnComponentBeginOverlap.AddDynamic(this, &AEnemyActor::OnOverlapBegin);
		LegCollision->OnComponentBeginOverlap.AddDynamic(this, &AEnemyActor::OnOverlapBegin);
	}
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
		if (OverlappedComp == HeadCollision)
		{
			// 頭に当たった時の処理

		}

		if (OverlappedComp == BodyCollision)
		{
			// 体に当たった時の処理

		}

		if (OverlappedComp == LegCollision)
		{
			// 足に当たった時の処理

		}
	}
}