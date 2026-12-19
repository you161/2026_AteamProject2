
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Enemy/AttackZone.h"
#include "TurnMoveActor.generated.h"

class USphereComponent;
class AEnemyManager;

// 曲線攻撃のデータ
USTRUCT(BlueprintType)
struct FTurnMoveAttackData
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (DisplayName = "大きさ"))
	float SpawnScale = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (DisplayName = "移動時間(速度)"))
	float MoveTime = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (DisplayName = "中継座標"))
	FVector ControlOffset = FVector::Zero();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (DisplayName = "継続範囲ダメージの設定"))
	FAttackZoneData AttackZoneData = {};
};

UCLASS()
class ATEAM_PROJECT_API ATurnMoveActor : public AActor
{
	GENERATED_BODY()
	
public:
	ATurnMoveActor();

	// 生成時の初期設定
	void SetParameters(
		const FTurnMoveAttackData& InTurnMoveAttackData,
		AActor* InTargetActor,
		float InGroundHeight
	);

	// 動かせる合図
	void EnableActive();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	UFUNCTION()
	void OnOverlapBegin(
		UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult);

private:
	// 生成させる前に呼び出す初期設定
	void SpawnedInitialize(AActor* SpawnedActor);
	
	// 回転の演出
	void MoveRoll();
	// 曲線の移動
	void MoveTurn();
	// 削除する前の処理
	void SpawnAndDestroySelf();
	// ベジエ曲線の公式
	FVector CalculateQuadraticBezier(FVector P0, FVector P1, FVector P2, float T);

private:
	// 目的地となるアクタ
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<AActor> TargetActor = nullptr;
	// 継続ダメージアクタ
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<AActor> AttackZoneClass = nullptr;

	// 生成時の演出の時間
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings|生成時の演出時間", meta = (AllowPrivateAccess = "true"))
	float SpawnTime = 0.0f;
	// 生成時の演出の回転速度
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings|生成時の回転速度", meta = (AllowPrivateAccess = "true"))
	float RollSpeed = 1.0f;
	// 攻撃の設定
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings|攻撃の設定", meta = (AllowPrivateAccess = "true"))
	FTurnMoveAttackData TurnMoveAttackData = {};
	// 床の高さ
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings|地面の高さ", meta = (AllowPrivateAccess = "true"))
	float GroundHeight = 0.0f;

private:
	TObjectPtr<AEnemyManager> EnemyManager = nullptr;
	TObjectPtr<USphereComponent> SphereComp = nullptr;

	FVector StartLocation = FVector::Zero();
	FVector TargetLocation = FVector::Zero();
	FVector TargetScale = FVector::Zero();
	float countTime = 0.0f;

	bool bIsValid = false;
	bool bIsActive = false;
	
};
