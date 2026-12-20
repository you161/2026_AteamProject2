
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Player/PlayerData.h"
#include "StaminaManager.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnStaminaChanged, float, Ratio, bool, bCanSprint);

UCLASS()
class ATEAM_PROJECT_API AStaminaManager : public AActor
{
	GENERATED_BODY()
	
public:	
	AStaminaManager();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;

	//スタミナの減少と回復を制御する関数
	void SetIsSprinting(bool bSprinting) { bIsSprinting = bSprinting; }
	//ダッシュ中かどうかを返す
	bool GetIsSprinting() const { return bIsSprinting && bCanSprint; }
	//ダッシュ可能かどうかを返す
	bool GetCanSprint() const { return bCanSprint; }
	//現在のスタミナ割合
	float GetStaminaRatio() const { return (PlayerData->MaxStamina > 0.0f) ? Stamina / PlayerData->MaxStamina : 0.0f; }
	//指定した量だけスタミナを即時回復する
	void RecoverStamina();
	//移動中かどうかを設定する
	void SetIsMoving(bool bMoving) { bIsMoving = bMoving; }

	FOnStaminaChanged OnStaminaChanged;

private:
	//スタミナの減少と回復を処理する関数
	void Sprint(float DeltaTime);
	//回復量に応じてダッシュ可能状態に戻す
	void UpdateCanSprint();

protected:
	//プレイヤーのデータを格納するデータアセット
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "PlayerData")
	TObjectPtr<UPlayerData> PlayerData = nullptr;

private:
	//ダッシュ可能かどうかを保持する変数
	bool bCanSprint = true;
	//ダッシュ中かどうかを保持する変数
	bool bIsSprinting = false;
	//現在のスタミナ値
	float Stamina = 0.0f;
	//回復待ちの残り時間
	float RecoverDelayTimer = 0.0f;
	//前回通知した値(変化したときだけ通知するため)
	float LastNotifiedStamina = -1.0f;
	bool bLastNotifiedCanSprint = true;
	//移動中かどうかを保持する変数
	bool bIsMoving = false;
};