// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GhostActor.generated.h"

class UStaticMeshComponent;

UCLASS()
class ATEAM_PROJECT_API AGhostActor : public AActor
{
	GENERATED_BODY()
	
public:
	AGhostActor();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	// プレイヤーのアクタ
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<APawn> PlayerPawn = nullptr;
	// AOEクラス
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Components")
	TSubclassOf<AActor> RushAOEClass = nullptr;

	// 突進距離
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings")
	float RushDistance = 0.0f;
	// 突進までの時間
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings")
	float InitialDelay = 0.0f;
	// 突進時間(速度)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings")
	float RushTime = 0.0f;

	UFUNCTION()
	void OnOverlapBegin(
		UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult);

private:
	TObjectPtr<UStaticMeshComponent> MeshComp = nullptr;
	TObjectPtr<AActor> RushAOE = nullptr;

	FVector StartLocation = FVector::Zero();
	FVector TargetLocation = FVector::Zero();

	float countTime = 0.0f;
	bool bIsRush = false;

};
