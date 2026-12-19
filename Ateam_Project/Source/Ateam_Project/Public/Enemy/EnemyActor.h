// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Health/HealthManager.h"
#include "EnemyActor.generated.h"

DECLARE_MULTICAST_DELEGATE(FOnEnemyDamaged);

class UBoxComponent;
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

	void SetBoxCollision();

	// プレイヤーのアクター
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings|PlayerPawn")
	TObjectPtr<APawn> PlayerPawn = nullptr;
	//HPを管理するマネージャー
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Settings|Health")
	TObjectPtr<AHealthManager> HealthManager = nullptr;
	//SEを管理するマネージャー
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Settings|SE")
	TObjectPtr<ASEManager> SEManager = nullptr;

	UFUNCTION()
	void OnOverlapBegin(
		UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult);

private:
	TObjectPtr<AEnemyManager> EnemyManager = nullptr;

	TObjectPtr<UBoxComponent> HeadCollision = nullptr;
	TObjectPtr<UBoxComponent> BodyCollision = nullptr;
	TObjectPtr<UBoxComponent> LegCollision = nullptr;
	
	bool bIsValid = false;

	//ダメージを受けたときに呼ばれる
	void OnDamaged(ECharacterType DamagedType);
	//被ダメージ時の点滅コンポーネント
	UPROPERTY()
	TObjectPtr<UDamageFlashComponent> DamageFlashComponent = nullptr;
};
