#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RecoveryItemBase.generated.h"

class USphereComponent;

UCLASS(Abstract)
class ATEAM_PROJECT_API ARecoveryItemBase : public AActor
{
	GENERATED_BODY()

public:
	ARecoveryItemBase();
	virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;

protected:
	//回復処理
	virtual bool ApplyEffect() { return false; }

	UPROPERTY(VisibleAnywhere, Category = "Item")
	TObjectPtr<USphereComponent> Collision = nullptr;
};