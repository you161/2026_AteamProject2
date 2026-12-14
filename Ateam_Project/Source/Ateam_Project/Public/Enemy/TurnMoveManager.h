// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Enemy/TurnMoveActor.h"
#include "TurnMoveManager.generated.h"

UCLASS()
class ATEAM_PROJECT_API ATurnMoveManager : public AActor
{
	GENERATED_BODY()
	
public:
	ATurnMoveManager();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	void SetInitalize(int32 Count, float Delay);

	// TurnMoveActorのクラス
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Components")
	TSubclassOf<ATurnMoveActor> TurnMoveActor = nullptr;

	// 攻撃のする角度
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings")
	float AttackAngle = 0.0f;
	// 回転回数
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings")
	int32 RotateCount = 0;
	// 回転速度(一周にかかる時間)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings")
	float RotateTime = 0.0f;

public:
	TArray<TObjectPtr<ATurnMoveActor>> TurnMoveArray = {};

	int32 SpawnCount = 0;
	float InitialDelay = 0.0f;
	float countTime = 0.0f;
};
