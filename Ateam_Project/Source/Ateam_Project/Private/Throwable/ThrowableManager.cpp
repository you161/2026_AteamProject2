#include "Throwable/ThrowableManager.h"
#include "Throwable/ThrowableObject.h"
#include "Throwable/ThrowableObjectSpawner.h"
#include "Input/InputManager.h"
#include "Input/InputReceiver.h"
#include "Player/PlayerDamageData.h"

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
	if (IsValid(InputManager))
	{
		InputManager->OnInteract.RemoveAll(this);
	}

	Super::EndPlay(EndPlayReason);
}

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

	if (!IsValid(HeldObject))
	{
		AThrowableObject* NewObject = ThrowableObjectSpawner->SpawnObject(Player, this);
		HeldObject = NewObject;
		HeldObject->OnPickedUp(Player);
	}
}

//投げたアイテムが敵に当たったことを通知する
void AThrowableManager::NotifyHitEnemy()
{
	OnHitEnemy.Broadcast();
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

//投擲入力が来た時の処理
void AThrowableManager::HandleInteract()
{
	if (IsValid(HeldObject))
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
	if (!IsValid(HeldObject) || !IsValid(Player))
	{
		return;
	}

	//投げた時の個数はアイテム自身に持たせる
	HeldObject->OnThrown(Player->GetActorForwardVector());
	HeldObject = nullptr;

	//投げたことを通知する
	OnThrowStarted.Broadcast();
}

bool AThrowableManager::HasThrowable() const
{
	return IsValid(HeldObject);
}