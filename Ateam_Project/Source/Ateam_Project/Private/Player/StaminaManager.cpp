
#include "Player/StaminaManager.h"

AStaminaManager::AStaminaManager()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AStaminaManager::BeginPlay()
{
	Super::BeginPlay();

	//PlayerDataが無効なら以降の処理をすべて止める
	if (!IsValid(PlayerData))
	{
		UE_LOG(LogTemp, Error, TEXT("%s: PlayerData is not set."), *GetName());
		SetActorTickEnabled(false);
		return;
	}

	bCanSprint = true;
	Stamina = PlayerData->MaxStamina;
}

void AStaminaManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	Sprint(DeltaTime);

	//値が変わったときだけ通知する
	if (!FMath::IsNearlyEqual(Stamina, LastNotifiedStamina) || bCanSprint != bLastNotifiedCanSprint)
	{
		LastNotifiedStamina = Stamina;
		bLastNotifiedCanSprint = bCanSprint;
		OnStaminaChanged.Broadcast(GetStaminaRatio(), bCanSprint);
	}
}

//スタミナの減少と回復を制御する関数
void AStaminaManager::Sprint(float DeltaTime)
{
	if (!IsValid(PlayerData))
	{
		return;
	}

	//移動中はスタミナを消費する(枯渇中は消費せず回復する)
	if (bCanSprint && bIsMoving)
	{
		const float DrainRate = bIsSprinting ? PlayerData->StaminaDrainRate : PlayerData->StaminaDrainRateNormal;
		Stamina -= DrainRate * DeltaTime;

		//消費している間は回復待ち時間をリセットし続ける
		RecoverDelayTimer = PlayerData->RecoverDelay;

		if (Stamina <= 0.0f)
		{
			Stamina = 0.0f;
			bCanSprint = false;
			bIsSprinting = false;
		}
		return;
	}

	//消費をやめた直後は回復を始めずに待つ
	if (RecoverDelayTimer > 0.0f)
	{
		RecoverDelayTimer -= DeltaTime;
		return;
	}

	//スタミナを回復する
	if (Stamina < PlayerData->MaxStamina)
	{
		Stamina = FMath::Min(Stamina + PlayerData->StaminaRecoverRate * DeltaTime, PlayerData->MaxStamina);
	}

	UpdateCanSprint();
}

void AStaminaManager::RecoverStamina()
{
	//0以下はリターン
	if (!IsValid(PlayerData) || PlayerData->ItemRecoverAmount <= 0.0f)
	{
		return;
	}

	Stamina = FMath::Min(Stamina + PlayerData->ItemRecoverAmount, PlayerData->MaxStamina);
	UpdateCanSprint();
}

void AStaminaManager::UpdateCanSprint()
{
	if (!bCanSprint && Stamina >= PlayerData->MaxStamina * PlayerData->ResumeSprintRatio)
	{
		bCanSprint = true;
	}
}