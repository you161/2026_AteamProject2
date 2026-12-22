#include "Throwable/ThrowableManager.h"
#include "Throwable/ThrowableObject.h"
#include "Throwable/ThrowableObjectSpawner.h"
#include "Throwable/ThrowableObjectData.h"
#include "Input/InputManager.h"
#include "Input/InputReceiver.h"
#include "Player/PlayerDamageData.h"
#include "TimerManager.h"

DEFINE_LOG_CATEGORY(LogThrowable);

AThrowableManager::AThrowableManager()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AThrowableManager::BeginPlay()
{
	Super::BeginPlay();

	InitializeInputManager();
}

void AThrowableManager::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	GetWorldTimerManager().ClearTimer(PickUpCoolTimerHandle);

	if (IsValid(InputManager))
	{
		InputManager->OnInteract.RemoveAll(this);
	}

	Super::EndPlay(EndPlayReason);
}

//アイテムを持つ処理
//アイテムを持つ処理
void AThrowableManager::PickUp()
{
	if (!IsValid(Player))
	{
		UE_LOG(LogThrowable, Error, TEXT("Player is null in AThrowableManager::PickUp"));
		return;
	}

	if (!IsValid(ThrowableObjectSpawner))
	{
		UE_LOG(LogThrowable, Error, TEXT("ThrowableObjectSpawner is null in AThrowableManager::PickUp"));
		return;
	}

	if (!IsValid(ThrowableData))
	{
		UE_LOG(LogThrowable, Error, TEXT("ThrowableData is null in AThrowableManager::PickUp"));
		return;
	}

	//所持中、またはクールタイム中は拾えない
	if (IsHeldObjectValid() || IsPickUpCoolingDown())
	{
		return;
	}

	AThrowableObject* NewObject = ThrowableObjectSpawner->SpawnObject(Player, this);
	//生成失敗時にnullptrアクセスでクラッシュしないようにする
	if (!IsValid(NewObject))
	{
		return;
	}

	HeldObject = NewObject;
	HeldObject->OnDestroyed.AddDynamic(this, &AThrowableManager::HandleHeldObjectDestroyed);
	HeldObject->OnPickedUp(Player);
}

//持っているアイテムが破棄された時の処理
void AThrowableManager::HandleHeldObjectDestroyed(AActor* DestroyedActor)
{
	if (DestroyedActor == HeldObject)
	{
		HeldObject = nullptr;
	}
}

//投擲入力が来た時の処理
void AThrowableManager::HandleInteract()
{
	if (IsHeldObjectValid())
	{
		Throw();
	}
	else
	{
		PickUp();
	}
}

//持っているアイテムを投げる
void AThrowableManager::Throw()
{
	if (!IsHeldObjectValid() || !IsValid(Player))
	{
		return;
	}

	//投げた後に破棄されても通知が来ないよう購読を外す
	HeldObject->OnDestroyed.RemoveDynamic(this, &AThrowableManager::HandleHeldObjectDestroyed);
	HeldObject->OnThrown(Player->GetActorForwardVector());
	HeldObject = nullptr;

	GetWorldTimerManager().SetTimer(PickUpCoolTimerHandle, ThrowableData->PickUpCoolTime, false);

	OnThrowStarted.Broadcast();
}

bool AThrowableManager::IsHeldObjectValid() const
{
	return IsValid(HeldObject) && !HeldObject->IsActorBeingDestroyed();
}

bool AThrowableManager::HasThrowable() const
{
	return IsHeldObjectValid();
}

//InputManagerを取得して投擲入力を購読する
void AThrowableManager::InitializeInputManager()
{
	AInputReceiver* InputReceiver = Cast<AInputReceiver>(GetWorld()->GetFirstPlayerController());

	if (!IsValid(InputReceiver))
	{
		UE_LOG(LogThrowable, Error, TEXT("InputReceiver is not found in AThrowableManager::InitializeInputManager"));
		return;
	}

	InputManager = InputReceiver->GetInputManager();

	if (!IsValid(InputManager))
	{
		UE_LOG(LogThrowable, Error, TEXT("InputManager is null in AThrowableManager::InitializeInputManager"));
		return;
	}

	InputManager->OnInteract.AddUObject(this, &AThrowableManager::HandleInteract);
}

bool AThrowableManager::IsPickUpCoolingDown() const
{
	return GetWorldTimerManager().IsTimerActive(PickUpCoolTimerHandle);
}

float AThrowableManager::GetPickUpCoolTimeRemaining() const
{
	//タイマーが動いていない時は-1が返るので0に丸める
	return FMath::Max(0.0f, GetWorldTimerManager().GetTimerRemaining(PickUpCoolTimerHandle));
}

//投げたアイテムが敵に当たったことを通知する
void AThrowableManager::NotifyHitEnemy()
{
	OnHitEnemy.Broadcast();
}

//爆発にプレイヤーが巻き込まれたことを通知する
void AThrowableManager::NotifyExplosionHitPlayer(float DamageAmount)
{
	OnExplosionHitPlayer.Broadcast(DamageAmount);
}

//ロックオン対象が変わった時に通知する
void AThrowableManager::NotifyLockOnTargetChanged(AActor* NewTarget)
{
	OnLockOnTargetChanged.Broadcast(NewTarget);
}