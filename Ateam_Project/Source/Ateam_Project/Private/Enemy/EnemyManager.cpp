
#include "Enemy/EnemyManager.h"
#include "Kismet/GamePlayStatics.h"
#include "DrawDebugHelpers.h"

#include "Health/HealthManager.h"
#include "Enemy/EnemyActor.h"
#include "Enemy/FallActor.h"
#include "Enemy/FallActorManager.h"
#include "Enemy/TurnMoveActor.h"
#include "Enemy/TurnMoveManager.h"
#include "Enemy/GhostActor.h"
#include "Enemy/GhostActorManager.h"

AEnemyManager::AEnemyManager()
{
	PrimaryActorTick.bCanEverTick = true;

}

void AEnemyManager::BeginPlay()
{
	Super::BeginPlay();

	if (!IsValid(EnemyData))
	{
		UE_LOG(LogTemp, Warning, TEXT("EnemyData is not set in EnemyManager."));
		return;
	}

	HealthManager = Cast<AHealthManager>(UGameplayStatics::GetActorOfClass(GetWorld(), AHealthManager::StaticClass()));
	if (!IsValid(HealthManager))
	{
		UE_LOG(LogTemp, Warning, TEXT("HealthManager is not set in EnemyManager."));
		return;
	}

	if (!IsValid(PlayerPawn))
	{
		UE_LOG(LogTemp, Warning, TEXT("PlayerPawn is not set in EnemyManager."));
	}

	// 敵のアクタポインタを取得
	EnemyActor = Cast<AActor>(UGameplayStatics::GetActorOfClass(GetWorld(), AEnemyActor::StaticClass()));
	if (!IsValid(EnemyActor))
	{
		UE_LOG(LogTemp, Warning, TEXT("EnemyActor is not find in EnemyManager."));
	}

	// 床の高さを取得
	SetGroundHeight();

	// フェーズ
	EnemyPhase = EEnemyPhase::Waiting;

	// HPの取得
	MaxEnemyHealth = HealthManager->GetHealth(ECharacterType::Enemy);

	
	countTime = 0.0f;
}

void AEnemyManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!IsValid(EnemyData) || !IsValid(PlayerPawn) || !IsValid(EnemyActor) || !IsValid(HealthManager))
	{
		return;
	}

	if (!EnemyData->bIsSpawnAttack)
	{
		return;
	}

	// 敵のHPの確認
	CurrentEnemyHealth = HealthManager->GetHealth(ECharacterType::Enemy);
	if (CurrentEnemyHealth / MaxEnemyHealth <= 0.5f && EnemyPhase == EEnemyPhase::FirstHalf)
	{
		EnemyPhase = EEnemyPhase::Transition;
		ClearActiveAttacks();
		countTime = 0;
	}

	countTime += DeltaTime;

	switch (EnemyPhase)
	{
	// 攻撃の生成
	case EEnemyPhase::FirstHalf:
	case EEnemyPhase::SecondHalf:
		ProcessAttackQueue();

		if (AttackStateList.IsEmpty())
		{
			countTime = 0.0f;
			SetAttackStateData();
		}
		break;

	// プレイヤーから攻撃を受けるまで
	case EEnemyPhase::Waiting:
		EnemyPhase = EEnemyPhase::FirstHalf;
		SetAttackStateData();
		break;

	// 後半戦になる演出
	case EEnemyPhase::Transition:
		EnemyPhase = EEnemyPhase::SecondHalf;
		SetAttackStateData();
		break;
	}
}

void AEnemyManager::EndPlay(const EEndPlayReason::Type EndPlayReason)
{

	Super::EndPlay(EndPlayReason);
}

// 各アクタの生成管理
AActor* AEnemyManager::SpawnActorByType(EAttackType Type, FVector SpawnLocation)
{
	FActorSpawnParameters SpawnParam;
	SpawnParam.Owner = this;
	SpawnParam.CustomPreSpawnInitalization = [this, Type](AActor* SpawnedActor)
		{
			SpawnedInitial(SpawnedActor, Type, CurrentAttackState);
		};

	for (const TPair<EAttackType, TSubclassOf<AActor>> Pair : EnemyClassMap)
	{
		if (Pair.Key == Type)
		{
			return GetWorld()->SpawnActor<AActor>(Pair.Value, FTransform(FQuat::Identity, SpawnLocation), SpawnParam);
		}
	}

	return nullptr;
}

// 各アクタの生成時の初期設定
void AEnemyManager::SpawnedInitial(AActor* SpawnedActor, EAttackType Type, FAttackState Item)
{
	switch (Type)
	{
	case EAttackType::Fall:
		if (AFallActorManager* FallActorManager = Cast<AFallActorManager>(SpawnedActor))
		{
			FallActorManager->SetParameters(Item.FallAttackManagerData, FallActorSpawnActorList, GroundHeight);
		}
		break;

	case EAttackType::TurnMove:
		if (ATurnMoveActor* TurnMoveActor = Cast<ATurnMoveActor>(SpawnedActor))
		{
			TurnMoveActor->SetParameters(Item.TurnMoveAttackData, PlayerPawn, GroundHeight);
		}
		break;

	case EAttackType::TurnMoveManager:
		if (ATurnMoveManager* TurnMoveManager = Cast<ATurnMoveManager>(SpawnedActor))
		{
			TurnMoveManager->SetParameters(Item.TurnMoveManagerData, EnemyActor, PlayerPawn, GroundHeight);
		}
		break;

	case EAttackType::Ghost:
		if (AGhostActorManager* GhostActorManager = Cast<AGhostActorManager>(SpawnedActor))
		{
			GhostActorManager->SetParameters(Item.GhostAttackManagerData, GhostActorSpawnActorList, PlayerPawn, GroundHeight);
		}
		break;

	case EAttackType::AreaAttack:
		if (AAreaAttack* AreaAttack = Cast<AAreaAttack>(SpawnedActor))
		{
			AreaAttack->SetParameters(Item.AreaAttackData, AttackLocations, AttackLocationSizes);
		}
		break;

	default: break;

	}
}

void AEnemyManager::ProcessAttackQueue()
{
	while (AttackStateList.Num() > 0)
	{
		const FAttackState& Item = AttackStateList[0];

		if (countTime < Item.AttackTime)
		{
			break;
		}

		CurrentAttackState = Item;

		if (Item.AttackType == EAttackType::Reset)
		{
			AttackStateList.Empty();
			return;
		}

		// 生成座標の設定
		FVector SpawnLocation = EnemyActor->GetActorLocation();
		if (Item.AttackType == EAttackType::TurnMove)
		{
			const FVector Scale = EnemyActor->GetActorScale3D();

			SpawnLocation += EnemyActor->GetActorTransform().TransformVectorNoScale(TurnMoveOffset * Scale);;
		}

		// 生成
		AActor* SpawnActor = SpawnActorByType(Item.AttackType, SpawnLocation);

		if (IsValid(SpawnActor))
		{
			ActiveAttackActors.Add(SpawnActor);
			ActivateTurnMove(SpawnActor);
		}

		AttackStateList.RemoveAt(0);
	}
}

void AEnemyManager::ClearActiveAttacks()
{
	for (AActor* AttackActor : ActiveAttackActors)
	{
		if (IsValid(AttackActor))
		{
			AttackActor->Destroy();
		}
	}
	ActiveAttackActors.Empty();
}

void AEnemyManager::ActivateTurnMove(AActor* Actor)
{
	if (ATurnMoveActor* TurnMoveActor = Cast<ATurnMoveActor>(Actor))
	{
		TurnMoveActor->EnableActive();
	}

}

void AEnemyManager::SetAttackStateData()
{
	if (!IsValid(EnemyData))
	{
		return;
	}

	// 空にする
	AttackStateList.Empty();

	switch (EnemyPhase)
	{
	case EEnemyPhase::FirstHalf:
		AttackStateList = EnemyData->FirstHalfAttackStates;
		break;

	case EEnemyPhase::SecondHalf:
		AttackStateList = EnemyData->SecondHalfAttackStates;
		break;

	default: break;

	}

	// ソート
	AttackStateList.StableSort([](const FAttackState& A, const FAttackState& B)
		{
			return A.AttackTime < B.AttackTime;  // 昇順
		});
}

void AEnemyManager::SetGroundHeight()
{
	//マルチライントレース
	TArray<FHitResult> HitResult;
	FVector StartTrace = GetActorLocation();
	FVector EndTrace = StartTrace + TraceDistance;

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);

	//DrawDebugLine(GetWorld(), StartTrace, EndTrace, FColor::Green, false, 5.0f, 0, 2.0f);

	bool bIsHit = GetWorld()->LineTraceMultiByChannel(HitResult, StartTrace, EndTrace, ECC_Visibility, QueryParams);
	if (!bIsHit)
	{
		UE_LOG(LogTemp, Warning, TEXT("LineTrace is null in EnemyManager."));
		GroundHeight = 0.0f;
	}

	for (FHitResult& Hit : HitResult)
	{
		AActor* HitActor = Hit.GetActor();

		if (IsValid(HitActor) && HitActor->ActorHasTag(TEXT("Ground")))
		{
			GroundHeight = Hit.Location.Z;
		}
	}
}

//敵が攻撃を当てたことを通知する
void AEnemyManager::NotifyHitPlayer(EEnemyAttackType AttackType)
{
	OnHitPlayer.Broadcast(AttackType);
}