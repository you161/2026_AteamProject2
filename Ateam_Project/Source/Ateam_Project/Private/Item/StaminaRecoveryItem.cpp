#include "Item/StaminaRecoveryItem.h"
#include "Player/StaminaManager.h"
#include "Kismet/GameplayStatics.h"

void AStaminaRecoveryItem::BeginPlay()
{
	Super::BeginPlay();

	if (!IsValid(StaminaManager))
	{
		StaminaManager = Cast<AStaminaManager>(UGameplayStatics::GetActorOfClass(this, AStaminaManager::StaticClass()));
	}
}

bool AStaminaRecoveryItem::ApplyEffect()
{
	if (!IsValid(StaminaManager))
	{
		return false;
	}

	StaminaManager->RecoverStamina();
	return true;
}