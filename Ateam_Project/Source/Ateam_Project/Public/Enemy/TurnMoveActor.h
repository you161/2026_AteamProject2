// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TurnMoveActor.generated.h"

class USphereComponent;
class AEnemyActor;
class AAttackZone;
class AEnemyManager;

UENUM(BlueprintType)
enum class ETurnMoveState : uint8
{
	Spawn = 0,
	Ready,
	Active
};

UCLASS()
class ATEAM_PROJECT_API ATurnMoveActor : public AActor
{
	GENERATED_BODY()
	
public:
	ATurnMoveActor();

	FVector GetSpawnLocation();
	void MoveActive();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	void MoveRoll();
	void MoveTurn(float DeltaTime);
	void SpawnAndDestroySelf();

	UFUNCTION()  // BlueprintCallable, Category = "Bezier"
	FVector CalculateQuadraticBezier(FVector P0, FVector P1, FVector P2, float T);

	UFUNCTION()
	void OnOverlapBegin(
		UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult);

	// 継続ダメージエリアのクラス
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Components")
	TSubclassOf<AActor> AttackZoneClass = nullptr;

	// トレースの長さ
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings")
	FVector TraceDistance = FVector::Zero();
	// ベジエ曲線の中継点
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings")
	FVector ControlOffset = FVector::Zero();
	// 目的地まで飛んでいく移動速度
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings")
	float MoveSpeedTime = 1.0f;
	// 生成時の演出の時間
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings|生成時の演出時間")
	float SpawnTime = 0.0f;
	// 生成時の演出の回転速度
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings|生成時の回転速度")
	float RollSpeed = 1.0f;

private:
	ETurnMoveState TurnMoveState = ETurnMoveState::Spawn;
	TObjectPtr<USphereComponent> SphereComp = nullptr;
	TObjectPtr<AEnemyActor> EnemyActor = nullptr;
	TObjectPtr<AEnemyManager> EnemyManager = nullptr;

	FVector BaseLocation = FVector::Zero();
	FVector StartLocation = FVector::Zero();
	FVector StartSize = FVector::Zero();
	FVector TargetLocation = FVector::Zero();
	FVector DriftLocation = FVector::Zero();

	float MaxActorSize = 0.0f;
	float countTime = 0.0f;

	bool bIsValid = false;
	bool bIsMove = false;
};
