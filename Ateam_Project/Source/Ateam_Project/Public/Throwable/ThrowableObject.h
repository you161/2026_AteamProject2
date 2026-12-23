#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ThrowableState.h"
#include "Throwable/ThrowableLockOn.h"
#include "Effect/EffectManager.h"
#include "ThrowableObject.generated.h"

class USphereComponent;
class UThrowableObjectData;
class AThrowableManager;
class APlayerPawn;
class UStaticMeshComponent;
class UBombBlinkComponent;
class AEffectManager;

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
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	//生成時にマネージャーを注入する
	void SetThrowableManager(AThrowableManager* InManager);
	//生成時にエフェクトマネージャーを注入する
	void SetEffectManager(AEffectManager* AEffectManager);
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
	//指定位置に到達する放物線の初速を計算する
	FVector CalcArcVelocity(const FVector& TargetLocation) const;
	//爆発して、範囲内の敵（時間切れの場合はプレイヤーも）へのダメージを通知する
	void Explode(bool bIsTimeUp);
	//対象が変わっていればマネージャーに通知する
	void UpdateLockOnNotify(AActor* NewTarget);
	//最後に通知した対象
	TWeakObjectPtr<AActor> NotifiedTarget;
	void CountElapsedTime(float DeltaTime);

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
	//点滅コンポーネント
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ThrowableObject|Blink")
	TObjectPtr<UBombBlinkComponent> BlinkComponent = nullptr;

private:
	//現在の状態
	EThrowableState CurrentState = EThrowableState::Pickable;
	//持っているプレイヤー
	TWeakObjectPtr<APlayerPawn> HolderPawn = nullptr;
	//飛んでいく速度
	FVector CurrentVelocity = FVector::ZeroVector;;
	//時間計測用
	float ElapsedTime = 0.0f;
	//時間計測を行うかどうか
	bool bCanCountElapsedTime = false;
	//ロックオン中の敵
	FThrowableLockOn LockOn;
	//点滅開始済みかどうか
	bool bBlinkStarted = false;
	//二重に爆発しないためのフラグ
	bool bHasExploded = false;
	//地面に着地したかどうか
	bool bIsLanded = false;

	UPROPERTY()
	TObjectPtr<AEffectManager> EffectManager = nullptr;
};