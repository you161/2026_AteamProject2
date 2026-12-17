#include "Item/HealthRecoveryItem.h"
#include "Health/HealthManager.h"
#include "Kismet/GameplayStatics.h"

void AHealthRecoveryItem::BeginPlay()
{
	Super::BeginPlay();

	if (!IsValid(HealthManager))
	{
		HealthManager = Cast<AHealthManager>(UGameplayStatics::GetActorOfClass(this, AHealthManager::StaticClass()));
	}
}

bool AHealthRecoveryItem::ApplyEffect()
{
	if (!IsValid(HealthManager))
	{
		return false;
	}

	HealthManager->Heal(ECharacterType::Player);
	return true;
}