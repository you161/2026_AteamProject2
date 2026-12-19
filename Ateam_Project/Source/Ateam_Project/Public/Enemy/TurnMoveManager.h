// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Enemy/TurnMoveActor.h"
#include "TurnMoveManager.generated.h"

class AEnemyManager;

// 曲線攻撃(複数)のデータ
USTRUCT(BlueprintType)
struct FTurnMoveManagerData
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (DisplayName = "個数"))
	int SpawnCount = 1;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (DisplayName = "待機時間"))
	float SpawnInterval = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (DisplayName = "回転させる半径ベクトル"))
	FVector RotatedOffset = FVector::Zero();
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (DisplayName = "回転回数"))
	int32 LoopCount = 1;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (DisplayName = "回転速度(一周にかかる時間)"))
	float RotateTime = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (DisplayName = "TurnMoveの設定"))
	FTurnMoveAttackData TurnMoveAttackData = {};
};

UCLASS()
class ATEAM_PROJECT_API ATurnMoveManager : public AActor
{
	GENERATED_BODY()
	
public:
	ATurnMoveManager();

	// 生成時の初期設定
	void SetParameters(
		const FTurnMoveManagerData& InTurnMoveManager,
		AActor* InCenterActor,
		AActor* InTargetActor,
		float InGroundHeight
	);

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	// 生成時に呼ばれる
	void SpawnedInitialize(AActor* SpawnedActor);
	// 生成したアクタを周回させる
	void OrbitingActors();

private:
	// 曲線攻撃のアクタクラス
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<AActor> TurnMoveActorClass = nullptr;
	// 中心となるアクタ
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<AActor> CenterActor = nullptr;
	// ターゲットとなるアクタ
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<AActor> TargetActor = nullptr;

	// 攻撃の設定
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings", meta = (AllowPrivateAccess = "true"))
	FTurnMoveManagerData TurnMoveManagerData = {};
	// 地面の高さ
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings", meta = (AllowPrivateAccess = "true"))
	float GroundHeight = 0.0f;

private:
	TObjectPtr<AEnemyManager> EnemyManager = nullptr;
	TArray<TPair<TObjectPtr<AActor>, float>> TurnMoveArray = {};
	TArray<AActor*> SpawnedChildren = {};

	float PrevAngle = 0.0f;
	float countTime = 0.0f;
	int32 RotatedCount = 0;
	
	bool bIsActive = false;
};
