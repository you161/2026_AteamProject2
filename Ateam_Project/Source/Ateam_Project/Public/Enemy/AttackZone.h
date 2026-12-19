// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AttackZone.generated.h"

class USphereComponent;
class AEnemyActor;
class AEnemyManager;

USTRUCT(BlueprintType)
struct FAttackZoneData
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (DisplayName = "サイズ"))
	float ZoneSize = 1.0f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (DisplayName = "ダメージ間隔"))
	float DamageInterval = 1.0f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (DisplayName = "継続時間"))
	float Duration = 1.0f;
};

UCLASS()
class ATEAM_PROJECT_API AAttackZone : public AActor
{
	GENERATED_BODY()
	
public:
	AAttackZone();

	// 生成時に呼び出す
	void SetParameters(const FAttackZoneData& InAttackZoneData);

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

	UFUNCTION()
	void OnOverlapEnd(
		UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex);

private:
	// 開始時範囲を広げる
	void ExpandZone();
	// プレイヤーが判定内にいるときダメージを与える
	void ApplyZoneDamage();

private:

	UPROPERTY(VisibleAnywhere, Category = "Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<USphereComponent> SphereComp = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings", meta = (AllowPrivateAccess = "true"))
	float SetTime = 0.05f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings", meta = (AllowPrivateAccess = "true"))
	FAttackZoneData AttackZoneData = {};

private:
	TObjectPtr<AEnemyManager> EnemyManager = nullptr;
	FTimerHandle SizeTimerHandle;
	FTimerHandle DamageTimerHandle;
	FTimerHandle DestroyTimerHandle;

	FVector MaxActorSize = FVector::Zero();
	float MaxSphereRadius = 0.0f;

	float countTime = 0.0f;
	bool bIsActive = false;
};