#include "Item/RecoveryItemBase.h"
#include "Components/SphereComponent.h"
#include "GameFramework/Pawn.h"

ARecoveryItemBase::ARecoveryItemBase()
{
	PrimaryActorTick.bCanEverTick = false;
	Collision = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
	RootComponent = Collision;
}

void ARecoveryItemBase::NotifyActorBeginOverlap(AActor* OtherActor)
{
	Super::NotifyActorBeginOverlap(OtherActor);

	if(OtherActor->ActorHasTag(TEXT("Player")) && ApplyEffect())
	{
		Destroy();
	}
}