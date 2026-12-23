// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Health/HealthManager.h"
#include "EnemyActor.generated.h"

DECLARE_MULTICAST_DELEGATE(FOnEnemyDamaged);

class USphereComponent;
class UDamageFlashComponent;
class ASEManager;
class AEnemyManager;

UENUM(BlueprintType)
enum class EEnemyState : uint8
{
	Ready = 0,
	Active
};

UCLASS()
class ATEAM_PROJECT_API AEnemyActor : public AActor
{
	GENERATED_BODY()
	
public:	
	AEnemyActor();

	void SetMoveActive();

	FOnEnemyDamaged OnEnemyDamaged;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason)override;

	UFUNCTION()
	void OnOverlapBegin(
		UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult);

private:
	void SetBoxCollision();

private:
	// プレイヤーのアクター
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings|PlayerPawn", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<APawn> PlayerPawn = nullptr;
	//HPを管理するマネージャー
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Settings|Health", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<AHealthManager> HealthManager = nullptr;
	//SEを管理するマネージャー
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Settings|SE", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<ASEManager> SEManager = nullptr;

	// 移動の上下の最大値
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Settings|Movement", meta = (AllowPrivateAccess = "true"))
	float MaxLeftRight = 0.0f;
	// 移動の上下の最大値
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Settings|Movement", meta = (AllowPrivateAccess = "true"))
	float MaxUpDown = 0.0f;
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Settings|Movement", meta = (AllowPrivateAccess = "true"))
	float MoveSpeedTime = 0.0f;

private:
	TObjectPtr<AEnemyManager> EnemyManager = nullptr;
	TObjectPtr<USphereComponent> SphereComp = nullptr;

	FVector StartLocation = FVector::Zero();
	float countTime = 0.0f;
	
	bool bIsRight = false;
	bool bIsValid = false;

	//ダメージを受けたときに呼ばれる
	void OnDamaged(ECharacterType DamagedType);
	//被ダメージ時の点滅コンポーネント
	UPROPERTY()
	TObjectPtr<UDamageFlashComponent> DamageFlashComponent = nullptr;
};
