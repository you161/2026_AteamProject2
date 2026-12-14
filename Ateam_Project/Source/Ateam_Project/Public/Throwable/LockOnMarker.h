
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LockOnMarker.generated.h"

class AThrowableManager;
class UWidgetComponent;

/*
* ロックオンマーカーを管理するクラス
*/
UCLASS()
class ATEAM_PROJECT_API ALockOnMarker : public AActor
{
	GENERATED_BODY()

public:
	ALockOnMarker();
	virtual void Tick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, Category = "LockOn")
	TObjectPtr<UWidgetComponent> Marker = nullptr;

	UPROPERTY(EditInstanceOnly, Category = "LockOn")
	TObjectPtr<AThrowableManager> ThrowableManager = nullptr;

	//敵の位置からのずれ
	UPROPERTY(EditAnywhere, Category = "LockOn")
	FVector Offset = FVector(0.0f, 0.0f, 150.0f);

private:
	void HandleTargetChanged(AActor* NewTarget);

	TWeakObjectPtr<AActor> Target;
};