// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FallActor.generated.h"

class UBoxComponent;
class AEnemyActor;
class AEnemyManager;

UCLASS()
class ATEAM_PROJECT_API AFallActor : public AActor
{
	GENERATED_BODY()
	
public:	
	AFallActor();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	void TickSize();
	void Falling(const float DeltaTime);
	
	UFUNCTION()
	void OnOverlapBegin(
		UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult);

	// 影のオブジェクト
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Conponents|ShadowActor")
	TSubclassOf<AActor> ShadowClass = nullptr;
	
	// 落ちる前の演出時間
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings|WiteTime")
	float WiteTime = 1.0f;
	// 落下時間
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings|FallTime")
	float FallTime = 1.0f;
	// 落とす高さ
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings|FallHeight")
	float FallHeight = 1000.0f;

private:
	TObjectPtr<AEnemyManager> EnemyManager = nullptr;
	TObjectPtr<UBoxComponent> BoxCollision = nullptr;

	TObjectPtr<AEnemyActor> EnemyActor = nullptr;
	TObjectPtr<AActor> ShadowActor = nullptr;

	FVector StartLocation = FVector::Zero();
	FVector TargetLocation = FVector::Zero();
	FVector TargetScale = FVector::Zero();

	float MaxActorSize = 0.0f;
	float FallSpeed = 0.0f;

	float countTime = 0.0f;

	bool bIsFalling = false;
};
