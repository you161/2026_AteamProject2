#include "Item/ItemSpawner.h"
#include "Item/RecoveryItemBase.h"
#include "Enemy/EnemyActor.h"
#include "TimerManager.h"

AItemSpawner::AItemSpawner()
{
	PrimaryActorTick.bCanEverTick = false;

	// レベルに配置するためのルート。
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	// 生成場所の設定欄を5か所分用意する。
	constexpr int32 DefaultSpawnPointCount = 5;
	SpawnPoints.SetNum(DefaultSpawnPointCount);
}

void AItemSpawner::BeginPlay()
{
	Super::BeginPlay();

	SpawnedItems.SetNum(SpawnPoints.Num());
	ReservedSlots.Init(false, SpawnPoints.Num());

	if (IsValid(TargetEnemy))
	{
		TargetEnemy->OnEnemyDamaged.AddUObject(this, &AItemSpawner::HandleEnemyDamaged);
	}
}

void AItemSpawner::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (IsValid(TargetEnemy))
	{
		TargetEnemy->OnEnemyDamaged.RemoveAll(this);
	}

	Super::EndPlay(EndPlayReason);
}

void AItemSpawner::HandleEnemyDamaged()
{
	RequestSpawn();
}

bool AItemSpawner::RequestSpawn()
{
	// 空いている場所を集めつつ、生成済みと生成待ちを数える。
	TArray<int32> EmptyIndices = {};
	int32 CurrentItemCount = 0;
	for (int32 Index = 0; Index < SpawnedItems.Num(); ++Index)
	{
		if (SpawnedItems[Index].IsValid() || ReservedSlots[Index])
		{
			++CurrentItemCount;
		}
		else if (IsValid(SpawnPoints[Index]))
		{
			EmptyIndices.Add(Index);
		}
	}

	if (EmptyIndices.IsEmpty() || CurrentItemCount >= MaxItemCount)
	{
		return false;
	}

	const int32 LocationIndex = EmptyIndices[FMath::RandRange(0, EmptyIndices.Num() - 1)];
	ReservedSlots[LocationIndex] = true;

	FTimerHandle TimerHandle;
	const FTimerDelegate TimerDelegate = FTimerDelegate::CreateUObject(this, &AItemSpawner::SpawnItem, LocationIndex);
	GetWorldTimerManager().SetTimer(TimerHandle, TimerDelegate, SpawnDelay, false);

	return true;
}

void AItemSpawner::SpawnItem(int32 LocationIndex)
{
	ReservedSlots[LocationIndex] = false;

	const TSubclassOf<ARecoveryItemBase> ItemClass = SelectItemClass();
	if (ItemClass == nullptr || !IsValid(SpawnPoints[LocationIndex]))
	{
		return;
	}

	// 敵の位置から飛び出させる。
	const FVector StartLocation = IsValid(TargetEnemy) ? TargetEnemy->GetActorLocation() : GetActorLocation();

	FActorSpawnParameters SpawnParameters;
	SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	ARecoveryItemBase* Item = GetWorld()->SpawnActor<ARecoveryItemBase>(ItemClass, StartLocation, FRotator::ZeroRotator, SpawnParameters);
	if (!IsValid(Item))
	{
		return;
	}

	SpawnedItems[LocationIndex] = Item;
	Item->LaunchTo(SpawnPoints[LocationIndex]->GetActorLocation());
}

TSubclassOf<ARecoveryItemBase> AItemSpawner::SelectItemClass() const
{
	int32 TotalWeight = 0;
	for (const FItemSpawnEntry& Entry : SpawnTable)
	{
		if (Entry.ItemClass != nullptr)
		{
			TotalWeight += Entry.Weight;
		}
	}

	if (TotalWeight <= 0)
	{
		return nullptr;
	}

	int32 RandomValue = FMath::RandRange(1, TotalWeight);
	for (const FItemSpawnEntry& Entry : SpawnTable)
	{
		if (Entry.ItemClass == nullptr)
		{
			continue;
		}

		RandomValue -= Entry.Weight;
		if (RandomValue <= 0)
		{
			return Entry.ItemClass;
		}
	}

	return nullptr;
}