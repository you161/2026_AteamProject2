#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ThrowableManager.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LogThrowable, Log, All);

class AThrowableObject;
class AThrowableObjectSpawner;
class UInputManager;
class UThrowableObjectData;

//投げたオブジェクトが敵に当たった時に通知するデリゲート
DECLARE_MULTICAST_DELEGATE(FOnThrowableHitEnemy);
//爆発にプレイヤーが巻き込まれた時に通知するデリゲート（引数はダメージ量）
DECLARE_MULTICAST_DELEGATE_OneParam(FOnExplosionHitPlayer, float);
//投げた瞬間に通知するデリゲート
DECLARE_MULTICAST_DELEGATE(FOnThrowStarted);
//ロックオン対象が変わった時に通知するデリゲート
DECLARE_MULTICAST_DELEGATE_OneParam(FOnLockOnTargetChanged, AActor*);
/**
 * 拾ったオブジェクトを管理するマネージャークラス。
 */
UCLASS()
class ATEAM_PROJECT_API AThrowableManager : public AActor
{
	GENERATED_BODY()

public:
	AThrowableManager();

	//アイテムを持つ処理
	void PickUp();
	//投げたアイテムが敵に当たったことを通知する
	void NotifyHitEnemy();
	//爆発にプレイヤーが巻き込まれたことを通知する
	void NotifyExplosionHitPlayer(float DamageAmount);
	//オブジェクトを所持しているかを返す
	bool HasThrowable() const;
	//ロックオン対象が変わった時に通知する
	void NotifyLockOnTargetChanged(AActor* NewTarget);
	//ロックオン対象が変わった時に呼ばれるデリゲート
	FOnLockOnTargetChanged OnLockOnTargetChanged;
	//投げたアイテムが敵に当たった時に呼ばれるデリゲート
	FOnThrowableHitEnemy OnHitEnemy;
	//爆発にプレイヤーが巻き込まれた時に呼ばれるデリゲート
	FOnExplosionHitPlayer OnExplosionHitPlayer;
	//投げた瞬間に通知するデリゲート
	FOnThrowStarted OnThrowStarted;

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	//InputManagerを取得して投擲入力を購読する
	void InitializeInputManager();
	//投擲入力が来た時に呼ばれる
	void HandleInteract();
	//持っているアイテムを投げる
	void Throw();
	//持っているアイテムが破棄された時に呼ばれる
	UFUNCTION()
	void HandleHeldObjectDestroyed(AActor* DestroyedActor);
	//持っているアイテムが有効かどうか（破棄中も無効扱い）
	bool IsHeldObjectValid() const;
	//PickUpがクールタイム中かを返す
	bool IsPickUpCoolingDown() const;
	//クールタイムの残り秒数を返す
	float GetPickUpCoolTimeRemaining() const;

protected:
	//プレイヤー
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "ThrowableManager|Player")
	TObjectPtr<AActor> Player = nullptr;
	//投げれるオブジェクトを生成するスポナー
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "ThrowableManager|ThrowableObjectSpawner")
	TObjectPtr<AThrowableObjectSpawner> ThrowableObjectSpawner = nullptr;
	//投げれるオブジェクトのデータ
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ThrowableManager|Data")
	TObjectPtr<UThrowableObjectData> ThrowableData = nullptr;

private:
	//現在持っているアイテム
	UPROPERTY(Transient)
	TObjectPtr<AThrowableObject> HeldObject = nullptr;
	//入力管理を行うオブジェクト
	UPROPERTY(Transient)
	TObjectPtr<UInputManager> InputManager = nullptr;

	//クールタイム計測用のタイマー
	FTimerHandle PickUpCoolTimerHandle;
};