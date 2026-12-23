
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GhostActor.generated.h"

class UStaticMeshComponent;
class AEnemyManager;

// ミニ敵のデータ
USTRUCT(BlueprintType)
struct FGhostAttackData
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (DisplayName = "大きさ"))
	float SpawnScale = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (DisplayName = "移動距離"))
	float MoveDistance = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (DisplayName = "移動時間(速度)"))
	float MoveTime = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (DisplayName = "方向が決まるまでの時間"))
	float InitialTime = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (DisplayName = "突進までの遅延"))
	float DashDelay= 0.0f;
};

UCLASS()
class ATEAM_PROJECT_API AGhostActor : public AActor
{
	GENERATED_BODY()

public:
	AGhostActor();

	// 生成時の初期設定
	void SetParameters(
		const FGhostAttackData& InGhostActor,
		AActor* InTargetActor,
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
	// 待機状態の処理
	void WaitPhase();
	// 突進処理の処理
	void DashMovement();
private:
	// AOEの表示非表示
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Components|AOE", meta = (AllowPrivateAccess = "true"))
	bool bIsDraw = true;
	// AOEクラス
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Components|AOE", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<AActor> DashAOEClass = nullptr;
	// プレイヤー
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<AActor> TargetActor = nullptr;

	// 攻撃設定
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings", meta = (AllowPrivateAccess = "true"))
	FGhostAttackData GhostAttackData = {};
	// 床の高さ
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings", meta = (AllowPrivateAccess = "true"))
	float GroundHeight = 0.0f;

private:
	TObjectPtr<AEnemyManager> EnemyManager = nullptr;
	TObjectPtr<AActor> DashAOE = nullptr;
	TObjectPtr<UStaticMeshComponent> MeshComp = nullptr;

	FVector StartLocation = FVector::Zero();
	FVector TargetLocation = FVector::Zero();

	float countTime = 0.0f;
	bool bIsDash = false;

};
