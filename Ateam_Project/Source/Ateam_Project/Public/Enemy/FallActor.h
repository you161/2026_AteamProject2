// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FallActor.generated.h"

class UBoxComponent;
class AEnemyManager;

// 落下攻撃のデータ
USTRUCT(BlueprintType)
struct FFallAttackData
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (DisplayName = "大きさ"))
	float SpawnScale = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (DisplayName = "落下する高さ"))
	float FallHeight = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (DisplayName = "落下時間(速度)"))
	float FallTime = 1.0f;
};

UCLASS()
class ATEAM_PROJECT_API AFallActor : public AActor
{
	GENERATED_BODY()
	
public:	
	AFallActor();

	void SetParameters(
		const FFallAttackData& InFallAttackData,
		float InGroundHeight
	);

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	
	UFUNCTION()
	void OnOverlapBegin(
		UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult);

private:
	// 影のアクタクラス
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<AActor> ShadowClass = nullptr;

	// 地面の高さ
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings", meta = (AllowPrivateAccess = "true"))
	float GroundHeight = 0.0f;
	// 攻撃の設定
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings", meta = (AllowPrivateAccess = "true"))
	FFallAttackData FallAttackData = {};

private:
	TObjectPtr<AEnemyManager> EnemyManager = nullptr;
	TObjectPtr<UBoxComponent> BoxCollision = nullptr;
	TObjectPtr<AActor> ShadowActor = nullptr;

	FVector StartLocation = FVector::Zero();
	FVector TargetScale = FVector::Zero();
	float countTime = 0.0f;

};
