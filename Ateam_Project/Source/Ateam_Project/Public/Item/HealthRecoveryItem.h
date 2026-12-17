#pragma once

#include "CoreMinimal.h"
#include "Item/RecoveryItemBase.h"
#include "HealthRecoveryItem.generated.h"

class AHealthManager;

UCLASS()
class ATEAM_PROJECT_API AHealthRecoveryItem : public ARecoveryItemBase
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	virtual bool ApplyEffect() override;

	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "HealthManager")
	TObjectPtr<AHealthManager> HealthManager = nullptr;
};