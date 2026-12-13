#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ThrowableManager.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LogThrowable, Log, All);

class AThrowableObject;
class AThrowableObjectSpawner;
class UInputManager;

// 投げたオブジェクトが敵に当たった時に通知するデリゲート
DECLARE_MULTICAST_DELEGATE(FOnThrowableHitEnemy);
DECLARE_MULTICAST_DELEGATE(FOnThrowStarted);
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
	//オブジェクトを所持しているかを返す
	bool HasThrowable() const;
	//投げたアイテムが敵に当たった時に呼ばれるデリゲート
	FOnThrowableHitEnemy OnHitEnemy;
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

protected:
	//プレイヤー
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "ThrowableManager|Player")
	TObjectPtr<AActor> Player = nullptr;
	//投げれるオブジェクトを生成するスポナー
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "ThrowableManager|ThrowableObjectSpawner")
	TObjectPtr<AThrowableObjectSpawner> ThrowableObjectSpawner = nullptr;

private:
	//現在持っているアイテム
	UPROPERTY(Transient)
	TObjectPtr<AThrowableObject> HeldObject = nullptr;
	//入力管理を行うオブジェクト
	UPROPERTY(Transient)
	TObjectPtr<UInputManager> InputManager = nullptr;
};