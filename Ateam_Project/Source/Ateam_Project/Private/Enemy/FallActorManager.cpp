// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/FallActorManager.h"
#include "Enemy/EnemyManager.h"

AFallActorManager::AFallActorManager()
{
	PrimaryActorTick.bCanEverTick = false;

}

void AFallActorManager::SetParameters(
	const FFallAttackManagerData& InFallAttackManagerData,
	const TArray<TObjectPtr<AActor>>& InSpawnActorList,
	float InGroundHeight
)
{
	FallAttackManagerData = InFallAttackManagerData;
	SpawnActorList = InSpawnActorList;
	GroundHeight = InGroundHeight;
}

void AFallActorManager::BeginPlay()
{
	Super::BeginPlay();
	
	EnemyManager = Cast<AEnemyManager>(GetOwner());
	if (!IsValid(EnemyManager))
	{
		UE_LOG(LogTemp, Warning, TEXT("EnemyManager is not owner in FallActorManager."));
	}

	// 生成場所の管理の初期化
	CurrentSpawnCount = 0;
	SpawnCountList.Reset();
	SpawnCountList.Init(0, SpawnActorList.Num());

	// 落下攻撃の生成
	GetWorld()->GetTimerManager().SetTimer(
		TimerHandle,
		this,
		&AFallActorManager::SpawnFallActor,
		FMath::Max(0.01f, FallAttackManagerData.SpawnInterval),
		true
	);
}

void AFallActorManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AFallActorManager::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(TimerHandle);
	}

	// 配列を退避してから破棄（再入・要素削除による参照破壊を防ぐ）
	TArray<TObjectPtr<AActor>> ChildrenToDestroy = MoveTemp(SpawnedChildren);
	SpawnedChildren.Empty();

	if (EndPlayReason != EEndPlayReason::EndPlayInEditor &&
		EndPlayReason != EEndPlayReason::Quit)
	{
		for (AActor* Child : ChildrenToDestroy)
		{
			if (IsValid(Child) && !Child->IsActorBeingDestroyed())
			{
				Child->Destroy();
			}
		}
	}

	Super::EndPlay(EndPlayReason);
}

void AFallActorManager::SpawnFallActor()
{
	if (FallAttackManagerData.SpawnCount <= 0 || SpawnedActorCount >= FallAttackManagerData.SpawnCount)
	{
		FinishSpawning();
		return;
	}

	++SpawnedActorCount;

	FActorSpawnParameters SpawnParam;
	SpawnParam.Owner = EnemyManager;
	SpawnParam.CustomPreSpawnInitalization = [this](AActor* SpawnedActor)
		{
			SpawnedInitialize(SpawnedActor);
		};

	// 生成座標の取得
	AActor* TargetActor = GetTargetActor();
	if (!IsValid(TargetActor))
	{
		UE_LOG(LogTemp, Warning, TEXT("SpawnLocation is not set in FallActorManager."));
		return ;
	}

	// ランダム範囲を生成する
	FVector Location = FVector::Zero();
	Location.X = FMath::RandRange(-FallAttackManagerData.RandomRange.X, FallAttackManagerData.RandomRange.X);
	Location.Y = FMath::RandRange(-FallAttackManagerData.RandomRange.Y, FallAttackManagerData.RandomRange.Y);

	AActor* SpawnActor = GetWorld()->SpawnActor<AActor>(FallActorClass, FTransform(TargetActor->GetActorLocation() + Location), SpawnParam);
	if (IsValid(SpawnActor))
	{
		SpawnedChildren.Add(SpawnActor);
	}
}

void AFallActorManager::FinishSpawning()
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(TimerHandle);
	}

	// 子アクタを道連れにせず、マネージャー自身だけ破棄する
	SpawnedChildren.Empty();
	this->Destroy();
}

void AFallActorManager::SpawnedInitialize(AActor* SpawnedActor)
{
	if (AFallActor* FallActor = Cast<AFallActor>(SpawnedActor))
	{
		FallActor->SetParameters(FallAttackManagerData.FallAttackData, GroundHeight);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("FallActor is not get in FallActorManager."));
	}
}

AActor* AFallActorManager::GetTargetActor()
{
	// アクタが設定されているか
	if (SpawnActorList.Num() <= 0)
	{
		return nullptr;
	}

	// 生成できる場所を探す
	TArray<int32> UnusedList;
	while (UnusedList.IsEmpty())
	{
		for (int index = 0; index < SpawnCountList.Num(); ++index)
		{
			if (SpawnCountList[index] >= CurrentSpawnCount)
			{
				continue;
			}

			UnusedList.Add(index);
		}

		// 全部使っているならリセット
		if (UnusedList.IsEmpty())
		{
			++CurrentSpawnCount;
		}
	}

	// ランダムに生成できる箇所から選択
	int32 SelectLocationIndex = FMath::RandRange(0, UnusedList.Num() - 1);
	// 生成した個所を使用済みに更新
	++SpawnCountList[UnusedList[SelectLocationIndex]];

	return SpawnActorList[UnusedList[SelectLocationIndex]].Get();
}