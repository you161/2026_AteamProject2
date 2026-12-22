
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Enemy/GhostActor.h"
#include "GhostActorManager.generated.h"

class AEnemyManager;

USTRUCT(BlueprintType)
struct FGhostAttackManagerData
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (DisplayName = "個数"))
	int SpawnCount = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (DisplayName = "生成間隔"))
	float SpawnInterval = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (DisplayName = "攻撃の設定"))
	FGhostAttackData GhostAttackData = {};
};

UCLASS()
class ATEAM_PROJECT_API AGhostActorManager : public AActor
{
	GENERATED_BODY()

public:
	AGhostActorManager();

	// 生成時の初期設定
	void SetParameters(
		const FGhostAttackManagerData& InGhostAttackManagerData,
		const TArray<TObjectPtr<AActor>>& InSpawnActorList,
		AActor* InTargetActor,
		float InGroundHeight
	);

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	// タイマーの関数
	void SpawnGhostActor();
	// タイマーが終わった際に呼び出す
	void FinishSpawning();
	// 生成時に呼び出す初期化
	void SpawnedInitialize(AActor* SpawnedActor);
	// 生成座標を取得する
	AActor* GetTargetActor();

private:
	// ミニ敵のアクタクラス
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<AActor> GhostActorClass = nullptr;
	// ターゲットの設定
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<AActor> TargetActor = nullptr;

	// 攻撃の設定
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings|攻撃の設定", meta = (AllowPrivateAccess = "true"))
	FGhostAttackManagerData GhostAttackManagerData = {};
	// 地面の高さ
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings|地面の高さ", meta = (AllowPrivateAccess = "true"))
	float GroundHeight = 0.0f;
	// 生成する座標
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings|生成する座標", meta = (AllowPrivateAccess = "true"))
	TArray<TObjectPtr<AActor>> SpawnActorList = {};

private:
	UPROPERTY()
	TObjectPtr<AEnemyManager> EnemyManager = nullptr;
	UPROPERTY()
	TArray<AActor*> SpawnedChildren = {};
	FTimerHandle TimerHandle;

	TArray<int32> UsedActorIndices = {};
	int32 SpawnedActorCount = 0;

};
