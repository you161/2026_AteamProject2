
#include "Player/StaminaManager.h"

AStaminaManager::AStaminaManager()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AStaminaManager::BeginPlay()
{
	Super::BeginPlay();
	bCanSprint = true;
	Stamina = MaxStamina;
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
	//移動中はスタミナを消費する(枯渇中は消費せず回復する)
	if (bCanSprint && bIsMoving)
	{
		const float DrainRate = bIsSprinting ? StaminaDrainRate : StaminaDrainRateNormal;
		Stamina -= DrainRate * DeltaTime;

		//消費している間は回復待ち時間をリセットし続ける
		RecoverDelayTimer = RecoverDelay;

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
	if (Stamina < MaxStamina)
	{
		Stamina = FMath::Min(Stamina + StaminaRecoverRate * DeltaTime, MaxStamina);
	}

	UpdateCanSprint();
}

void AStaminaManager::RecoverStamina()
{
	//0以下はリターン
	if (ItemRecoverAmount <= 0.0f)
	{
		return;
	}

	Stamina = FMath::Min(Stamina + ItemRecoverAmount, MaxStamina);
	UpdateCanSprint();
}

void AStaminaManager::UpdateCanSprint()
{
	if (!bCanSprint && Stamina >= MaxStamina * ResumeSprintRatio)
	{
		bCanSprint = true;
	}
}