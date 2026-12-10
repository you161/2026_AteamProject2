#include "Throwable/ThrowableObjectSpawner.h"
#include "Throwable/ThrowableObject.h"
#include "Throwable/ThrowableManager.h"
#include "TimerManager.h"
#include "Engine/World.h"

AThrowableObjectSpawner::AThrowableObjectSpawner()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AThrowableObjectSpawner::BeginPlay()
{
	Super::BeginPlay();

	if (!ObjectClass)
	{
		UE_LOG(LogThrowable, Error, TEXT("[%s] ObjectClass is not set."), *GetName());
	}
}

//投擲オブジェクトを生成する
AThrowableObject* AThrowableObjectSpawner::SpawnObject(AActor* Player, AThrowableManager* ThrowableManager)
{
	const FVector SpawnLocation = Player->GetActorLocation();
	const FTransform SpawnTransform(GetActorRotation(), SpawnLocation);

	AThrowableObject* SpawnedObject = GetWorld()->SpawnActorDeferred<AThrowableObject>(
		ObjectClass,
		SpawnTransform,
		nullptr,
		nullptr,
		ESpawnActorCollisionHandlingMethod::AlwaysSpawn
	);

	if (!IsValid(SpawnedObject))
	{
		UE_LOG(LogThrowable, Error, TEXT("[%s] Failed to spawn throwable object."), *GetName());
		return nullptr;
	}

	SpawnedObject->SetThrowableManager(ThrowableManager);
	SpawnedObject->FinishSpawning(SpawnTransform);

	return SpawnedObject;
}