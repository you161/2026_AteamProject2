#include "Item/HealthRecoveryItem.h"
#include "Health/HealthManager.h"
#include "Kismet/GameplayStatics.h"

bool AHealthRecoveryItem::ApplyEffect()
{
	if (!IsValid(HealthManager))
	{
		return false;
	}

	HealthManager->Heal(ECharacterType::Player);
	return true;
}