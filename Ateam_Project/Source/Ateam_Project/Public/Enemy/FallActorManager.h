
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Enemy/FallActor.h"
#include "FallActorManager.generated.h"

class AEnemyManager;

USTRUCT(BlueprintType)
struct FFallAttackManagerData
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (DisplayName = "個数"))
	int SpawnCount = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (DisplayName = "生成間隔"))
	float SpawnInterval = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (DisplayName = "生成のランダム範囲"))
	FVector2D RandomRange = FVector2D::Zero();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (DisplayName = "落下攻撃の設定"))
	FFallAttackData FallAttackData = {};
};

UCLASS()
class ATEAM_PROJECT_API AFallActorManager : public AActor
{
	GENERATED_BODY()
	
public:	
	AFallActorManager();

	// 生成時の初期設定
	void SetParameters(
		const FFallAttackManagerData& InFallAttackManagerData,
		const TArray<TObjectPtr<AActor>>& InSpawnActorList,
		float GroundHeight
	);

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	// タイマーの関数
	void SpawnFallActor();
	// タイマーが終わった時に呼び出す
	void FinishSpawning();
	// 生成時に呼び出す初期化
	void SpawnedInitialize(AActor* SpawnedActor);
	// 生成座標を取得する
	AActor* GetTargetActor();

private:
	// 落下攻撃のアクタクラス
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<AActor> FallActorClass = nullptr;

	// 攻撃の設定
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings", meta = (AllowPrivateAccess = "true"))
	FFallAttackManagerData FallAttackManagerData = {};
	//地面の高さ
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings", meta = (AllowPrivateAccess = "true"))
	float GroundHeight = 0.0f;
	// 生成座標のアクタ
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings", meta = (AllowPrivateAccess = "true"))
	TArray<TObjectPtr<AActor>> SpawnActorList = {};

private:
	UPROPERTY()
	TObjectPtr<AEnemyManager> EnemyManager = nullptr;
	UPROPERTY()
	TArray<TObjectPtr<AActor>> SpawnedChildren = {};

	FTimerHandle TimerHandle;

	TArray<int32> SpawnCountList = {};
	int32 CurrentSpawnCount = 0;
	int32 SpawnedActorCount = 0;
};
