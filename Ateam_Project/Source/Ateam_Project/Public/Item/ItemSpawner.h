#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ItemSpawner.generated.h"

class ARecoveryItemBase;
class AEnemyActor;

USTRUCT(BlueprintType)
struct FItemSpawnEntry
{
	GENERATED_BODY()

public:
	//出現させるアイテムのクラス
	UPROPERTY(EditAnywhere, Category = "Spawn")
	TSubclassOf<ARecoveryItemBase> ItemClass = nullptr;

	//出現する確率の重み
	UPROPERTY(EditAnywhere, Category = "Spawn", meta = (ClampMin = "0"))
	int32 Weight = 1;
};

//回復アイテムを生成するスポナー
UCLASS()
class ATEAM_PROJECT_API AItemSpawner : public AActor
{
	GENERATED_BODY()

public:
	AItemSpawner();

	//生成の通知を受け取り、生成できる場合は少し後に1個生成する
	UFUNCTION(BlueprintCallable, Category = "Spawn")
	bool RequestSpawn();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	//敵がダメージを受けたときの処理
	void HandleEnemyDamaged();

	//予約した場所へアイテムを生成して飛ばす
	void SpawnItem(int32 LocationIndex);

	//重みに応じてアイテムの種類を選ぶ
	TSubclassOf<ARecoveryItemBase> SelectItemClass() const;

private:
	//ダメージ通知を受け取る敵
	UPROPERTY(EditInstanceOnly, Category = "Spawn", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<AEnemyActor> TargetEnemy = nullptr;

	//通知を受けてから生成するまでの秒数
	UPROPERTY(EditAnywhere, Category = "Spawn", meta = (AllowPrivateAccess = "true", ClampMin = "0.01"))
	float SpawnDelay = 1.0f;

	//生成場所
	UPROPERTY(EditInstanceOnly, Category = "Spawn", meta = (AllowPrivateAccess = "true"))
	TArray<TObjectPtr<AActor>> SpawnPoints = {};

	//出現するアイテムの一覧
	UPROPERTY(EditAnywhere, Category = "Spawn", meta = (AllowPrivateAccess = "true"))
	TArray<FItemSpawnEntry> SpawnTable = {};

	//ステージ上に存在できる最大数
	UPROPERTY(EditAnywhere, Category = "Spawn", meta = (AllowPrivateAccess = "true", ClampMin = "0"))
	int32 MaxItemCount = 2;

	//生成済みのアイテムの配列
	TArray<TWeakObjectPtr<ARecoveryItemBase>> SpawnedItems = {};

	//生成待ちの場所
	TArray<bool> ReservedSlots = {};
};