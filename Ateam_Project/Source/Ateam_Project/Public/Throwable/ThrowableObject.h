#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ThrowableState.h"
#include "Throwable/ThrowableLockOn.h"
#include "ThrowableObject.generated.h"

class USphereComponent;
class UThrowableObjectData;
class AThrowableManager;
class APlayerPawn;
class UStaticMeshComponent;

/**
 * 投げることができるアイテム。
 */
UCLASS()
class ATEAM_PROJECT_API AThrowableObject : public AActor
{
	GENERATED_BODY()

public:
	AThrowableObject();

	virtual void Tick(float DeltaTime) override;

	//生成時にマネージャーを注入する
	void SetThrowableManager(AThrowableManager* InManager);
	//持たれた時の処理
	void OnPickedUp(AActor* Holder);
	//投げられた時の処理
	void OnThrown(const FVector& Direction);
	//持たれている状態かどうかを返す
	bool IsHeld() const { return CurrentState == EThrowableState::Held; }
	//ロックオン状態かどうかを返す
	bool HasLockOn() const { return LockOn.HasTarget(); }

protected:
	virtual void BeginPlay() override;

	//他のActorと重なった時に呼ばれる
	UFUNCTION()
	void OnOverlap(
		UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);

private:
	//指定方向に飛んでいく処理
	void UpdateThrownMovement(float DeltaTime);
	//敵に当たった時の処理
	void HitEnemy();
	//指定位置に到達する放物線の初速を計算する
	FVector CalcArcVelocity(const FVector& TargetLocation) const;

protected:
	//当たり判定
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Collision")
	TObjectPtr<USphereComponent> SphereCollision = nullptr;
	//投げれるオブジェクトを管理しているアクタ
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "ThrowableObject|ThrowableManager")
	TObjectPtr<AThrowableManager> ThrowableManager = nullptr;
	//投げれるオブジェクトのデータ
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ThrowableObject|Data")
	TObjectPtr<UThrowableObjectData> ThrowableData = nullptr;
	//メッシュ
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ThrowableObject|Mesh")
	TObjectPtr<UStaticMeshComponent> MeshComponent = nullptr;

private:
	//現在の状態
	EThrowableState CurrentState = EThrowableState::Pickable;
	//持っているプレイヤー
	TWeakObjectPtr<APlayerPawn> HolderPawn = nullptr;
	//飛んでいく速度
	FVector CurrentVelocity = FVector::ZeroVector;;
	//時間計測用
	float ElapsedTime = 0.0f;
	//ロックオン中の敵
	FThrowableLockOn LockOn;
};