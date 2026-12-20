#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Enemy/EnemyData.h"
#include "Enemy/AreaAttack.h"
#include "EnemyManager.generated.h"

class AHealthManager;
class AEnemyActor;
class AFallActor;
class AFallActorManager;
class ATurnMoveActor;
class ATurnMoveManager;
class AGhostActor;
class AGhostActorManager;

//敵の攻撃の種類
UENUM(BlueprintType)
enum class EEnemyAttackType : uint8
{
	Normal,
	Count UMETA(Hidden)
};

// 敵の攻撃フェーズ
UENUM(BlueprintType)
enum class EEnemyPhase : uint8
{
	Waiting = 0,
	FirstHalf,
	Transition,
	SecondHalf
};

//プレイヤーが被弾したことを通知するデリゲート
DECLARE_MULTICAST_DELEGATE_OneParam(FOnHitPlayer, EEnemyAttackType);

//敵からプレイヤーへの攻撃ヒット通知する
UCLASS()
class AEnemyManager : public AActor
{
	GENERATED_BODY()

public:
	AEnemyManager();

	//敵が攻撃を当てたときに呼ぶ
	void NotifyHitPlayer(EEnemyAttackType AttackType);
	//プレイヤーが被弾したときの通知
	FOnHitPlayer OnHitPlayer;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	// 各攻撃の生成
	AActor* SpawnActorByType(EAttackType Type, FVector SpawnLocation);
	// 生成時に呼び出す初期設定
	void SpawnedInitial(AActor* SpawnedActor, EAttackType Type, FAttackState Item);
	// 攻撃の呼び出し
	void ProcessAttackQueue();
	// 生成した攻撃を消す
	void ClearActiveAttacks();
	// 地面の高さを取得する
	void SetGroundHeight();
	// 攻撃データの取得
	void SetAttackStateData();
	// 生成管理の初期化
	void ResetSpawnCount();
	// 生成するアクタポインタを取得
	AActor* GetTargetActor(EAttackType);
	// 曲線攻撃の有効にさせる
	void ActivateTurnMove(AActor* Actor);
	
private:
	// 敵のデータアセット
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Components|EnemyData", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UEnemyData> EnemyData = nullptr;
	// プレイヤーのアクタ
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Components|PlayerPawn", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<APawn> PlayerPawn = nullptr;
	// 敵アクタクラス
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Components|EnemyClass", meta = (AllowPrivateAccess = "true"))
	TMap<EAttackType, TSubclassOf<AActor>> EnemyClassMap = {};

	// トレースの長さ
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings|Trace", meta = (AllowPrivateAccess = "true"))
	FVector TraceDistance = FVector::Zero();
	// 曲線攻撃の生成座標
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings|Offset", meta = (AllowPrivateAccess = "true"))
	FVector TurnMoveOffset = FVector::Zero();
	// 落下攻撃の生成座標アクタ
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings|Array|落下攻撃の座標", meta = (AllowPrivateAccess = "true"))
	TArray<TObjectPtr<AActor>> FallActorSpawnActorList = {};
	// ミニ敵攻撃の生成座標アクタ
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings|Array|ミニ敵攻撃の座標", meta = (AllowPrivateAccess = "true"))
	TArray<TObjectPtr<AActor>> GhostActorSpawnActorList = {};
	// エリア攻撃の生成座標
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings|Array|エリア攻撃の座標", meta = (AllowPrivateAccess = "true"))
	TArray<FAreaAttackLocationList> AttackLocations = {};
	// エリア攻撃のサイズ
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings|Array|エリア攻撃のサイズ", meta = (AllowPrivateAccess = "true"))
	TArray<FVector> AttackLocationSizes = {};


private:
	TObjectPtr<AHealthManager> HealthManager = nullptr;
	TObjectPtr<AActor> EnemyActor = nullptr;

	EEnemyPhase EnemyPhase = EEnemyPhase::Waiting;

	TArray<FAttackState> AttackStateList = {};
	FAttackState CurrentAttackState = {};
	TArray<AActor*> ActiveAttackActors = {};

	float MaxEnemyHealth = 0.0f;
	float CurrentEnemyHealth = 0.0f;

	float GroundHeight = 0.0f;
	float countTime = 0.0f;

};