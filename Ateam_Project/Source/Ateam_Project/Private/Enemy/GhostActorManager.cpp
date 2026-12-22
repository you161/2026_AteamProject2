// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/GhostActorManager.h"
#include "Enemy/EnemyManager.h"

AGhostActorManager::AGhostActorManager()
{
	PrimaryActorTick.bCanEverTick = true;

}

void AGhostActorManager::SetParameters(
	const FGhostAttackManagerData& InGhostAttackManagerData,
	const TArray<TObjectPtr<AActor>>& InSpawnActorList,
	AActor* InTargetActor,
	float InGroundHeight
)
{
	GhostAttackManagerData = InGhostAttackManagerData;
	SpawnActorList = InSpawnActorList;
	TargetActor = InTargetActor;
	GroundHeight = InGroundHeight;
}

void AGhostActorManager::BeginPlay()
{
	Super::BeginPlay();
	
	EnemyManager = Cast<AEnemyManager>(GetOwner());
	if (!IsValid(EnemyManager))
	{
		UE_LOG(LogTemp, Warning, TEXT("EnemyManager is not owner in FallActorManager."));
	}

	// 生成場所の管理の初期化
	UsedActorIndices.Reset();
	UsedActorIndices.Init(-1, SpawnActorList.Num());

	// 落下攻撃の生成
	GetWorld()->GetTimerManager().SetTimer(
		TimerHandle,
		this,
		&AGhostActorManager::SpawnGhostActor,
		FMath::Max(0.01f, GhostAttackManagerData.SpawnInterval),
		true
	);
}

void AGhostActorManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AGhostActorManager::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(TimerHandle);
	}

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

void AGhostActorManager::SpawnGhostActor()
{
	if (GhostAttackManagerData.SpawnCount <= 0 || SpawnedActorCount >= GhostAttackManagerData.SpawnCount)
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
	AActor* SpawnTargetActor = GetTargetActor();
	if (!IsValid(SpawnTargetActor))
	{
		UE_LOG(LogTemp, Warning, TEXT("SpawnLocation is not set in GhostActorManager."));
		return;
	}

	AActor* SpawnActor = GetWorld()->SpawnActor<AActor>(GhostActorClass, FTransform(SpawnTargetActor->GetActorLocation()), SpawnParam);
	if (IsValid(SpawnActor))
	{
		SpawnedChildren.Add(SpawnActor);
	}
}

void AGhostActorManager::FinishSpawning()
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(TimerHandle);
	}

	// 子アクタを道連れにせず、マネージャー自身だけ破棄する
	SpawnedChildren.Empty();
	Destroy();
}

void AGhostActorManager::SpawnedInitialize(AActor* SpawnedActor)
{
	if (AGhostActor* GhostActor = Cast<AGhostActor>(SpawnedActor))
	{
		GhostActor->SetParameters(GhostAttackManagerData.GhostAttackData, TargetActor, GroundHeight);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("GhostActor is not get in GhostActorManager."));
	}
}

AActor* AGhostActorManager::GetTargetActor()
{
	// アクタが設定されているか
	if (SpawnActorList.Num() <= 0)
	{
		return nullptr;
	}

	// 生成できる場所を探す
	TArray<int32> UnusedList;
	//UnusedList.Reserve(SpawnActorList.Num());
	for (int32 index = 0; index < SpawnActorList.Num(); ++index)
	{
		if (UsedActorIndices.Contains(index))
		{
			continue;
		}

		if (!IsValid(SpawnActorList[index]))
		{
			continue;
		}

		UnusedList.Add(index);
	}
	
	// 使える場所が残っていない場合
	if (UnusedList.IsEmpty())
	{
		return nullptr;
	}

	// ランダムに生成できる箇所から選択
	int32 SelectLocationIndex = FMath::RandRange(0, UnusedList.Num() - 1);
	// 生成した個所を使用済みに更新
	UsedActorIndices.Add(UnusedList[SelectLocationIndex]);

	return SpawnActorList[UnusedList[SelectLocationIndex]].Get();
}