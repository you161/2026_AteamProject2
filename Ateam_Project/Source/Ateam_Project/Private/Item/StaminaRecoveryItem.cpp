#include "Item/StaminaRecoveryItem.h"
#include "Player/StaminaManager.h"
#include "Kismet/GameplayStatics.h"

bool AStaminaRecoveryItem::ApplyEffect()
{
	if (!IsValid(StaminaManager))
	{
		return false;
	}

	StaminaManager->RecoverStamina();
	return true;
}