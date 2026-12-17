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
	virtual void Tick(float DeltaTime) override;

	// 現在地から着地点まで放物線を描いて飛ばす
	void LaunchTo(const FVector& InTargetLocation);
	virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;

protected:
	virtual void BeginPlay() override;
	//回復処理
	virtual bool ApplyEffect() { return false; }

private:
	//消えるまでのカウントと点滅の予約を開始する
	void StartLifeTimer();
	//点滅を開始する
	void StartBlink();
	//表示と非表示を切り替える
	void ToggleVisibility();

protected:
	UPROPERTY(VisibleAnywhere, Category = "Item")
	TObjectPtr<USphereComponent> Collision = nullptr;

private:
	UPROPERTY(EditDefaultsOnly, Category = "Item", meta = (AllowPrivateAccess = "true", ClampMin = "0.0"))
	float LifeTime = 10.0f;
	//着地するまでの秒数
	UPROPERTY(EditDefaultsOnly, Category = "Item|Launch", meta = (AllowPrivateAccess = "true", ClampMin = "0.1"))
	float FlightDuration = 1.0f;
	//放物線の高さ
	UPROPERTY(EditDefaultsOnly, Category = "Item|Launch", meta = (AllowPrivateAccess = "true", ClampMin = "0.0"))
	float ArcHeight = 300.0f;
	//飛び始めた位置
	FVector LaunchStartLocation = FVector::ZeroVector;
	//着地点
	FVector LaunchTargetLocation = FVector::ZeroVector;
	//飛び始めてからの秒数
	float FlightTime = 0.0f;
	//消える何秒前から点滅するか
	UPROPERTY(EditDefaultsOnly, Category = "Item|Blink", meta = (AllowPrivateAccess = "true", ClampMin = "0.0"))
	float BlinkDuration = 2.0f;
	//表示を切り替える間隔
	UPROPERTY(EditDefaultsOnly, Category = "Item|Blink", meta = (AllowPrivateAccess = "true", ClampMin = "0.01"))
	float BlinkInterval = 0.2f;

	FTimerHandle BlinkStartTimerHandle;
	FTimerHandle BlinkTimerHandle;
};