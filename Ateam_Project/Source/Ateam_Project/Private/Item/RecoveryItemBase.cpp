#include "Item/RecoveryItemBase.h"
#include "Components/SphereComponent.h"
#include "GameFramework/Pawn.h"
#include "TimerManager.h"

ARecoveryItemBase::ARecoveryItemBase()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;
	Collision = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
	RootComponent = Collision;
}

void ARecoveryItemBase::BeginPlay()
{
	Super::BeginPlay();
	StartLifeTimer();
}

void ARecoveryItemBase::LaunchTo(const FVector& InTargetLocation)
{
	LaunchStartLocation = GetActorLocation();
	LaunchTargetLocation = InTargetLocation;
	FlightTime = 0.0f;

	//飛行中は拾えないようにし、消えるまでの時間も止める
	SetActorEnableCollision(false);
	SetLifeSpan(0.0f);
	SetActorTickEnabled(true);

	GetWorldTimerManager().ClearTimer(BlinkStartTimerHandle);
	GetWorldTimerManager().ClearTimer(BlinkTimerHandle);
	SetActorHiddenInGame(false);
}

void ARecoveryItemBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	FlightTime += DeltaTime;
	const float Alpha = FMath::Clamp(FlightTime / FlightDuration, 0.0f, 1.0f);

	//直線移動に、中間で最大になる高さを足して放物線にする
	FVector NewLocation = FMath::Lerp(LaunchStartLocation, LaunchTargetLocation, Alpha);
	NewLocation.Z += 4.0f * ArcHeight * Alpha * (1.0f - Alpha);
	SetActorLocation(NewLocation);

	if (Alpha >= 1.0f)
	{
		SetActorTickEnabled(false);
		StartLifeTimer();
		SetActorEnableCollision(true);
	}
}

void ARecoveryItemBase::StartLifeTimer()
{
	SetLifeSpan(LifeTime);

	if (LifeTime <= 0.0f)
	{
		return;
	}

	const float BlinkStartDelay = LifeTime - BlinkDuration;
	if (BlinkStartDelay <= 0.0f)
	{
		StartBlink();
		return;
	}

	GetWorldTimerManager().SetTimer(BlinkStartTimerHandle, this, &ARecoveryItemBase::StartBlink, BlinkStartDelay, false);
}

void ARecoveryItemBase::StartBlink()
{
	GetWorldTimerManager().SetTimer(BlinkTimerHandle, this, &ARecoveryItemBase::ToggleVisibility, BlinkInterval, true);
}

void ARecoveryItemBase::ToggleVisibility()
{
	SetActorHiddenInGame(!IsHidden());
}

void ARecoveryItemBase::NotifyActorBeginOverlap(AActor* OtherActor)
{
	Super::NotifyActorBeginOverlap(OtherActor);

	if (OtherActor->ActorHasTag(TEXT("Player")) && ApplyEffect())
	{
		Destroy();
	}
}