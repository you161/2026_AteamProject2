#pragma once

#include "CoreMinimal.h"
#include "Item/RecoveryItemBase.h"
#include "StaminaRecoveryItem.generated.h"

class AStaminaManager;

UCLASS()
class ATEAM_PROJECT_API AStaminaRecoveryItem : public ARecoveryItemBase
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	virtual bool ApplyEffect() override;

	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "StaminaManager")
	TObjectPtr<AStaminaManager> StaminaManager = nullptr;
};