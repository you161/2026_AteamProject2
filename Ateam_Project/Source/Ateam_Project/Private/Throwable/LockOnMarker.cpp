#include "Throwable/LockOnMarker.h"
#include "Throwable/ThrowableManager.h"
#include "Components/WidgetComponent.h"

ALockOnMarker::ALockOnMarker()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;
	//敵が移動した後に追従する
	PrimaryActorTick.TickGroup = TG_PostUpdateWork;

	Marker = CreateDefaultSubobject<UWidgetComponent>(TEXT("Marker"));
	SetRootComponent(Marker);
	Marker->SetWidgetSpace(EWidgetSpace::Screen);
	Marker->SetDrawAtDesiredSize(true);
	Marker->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void ALockOnMarker::BeginPlay()
{
	Super::BeginPlay();
	Marker->SetVisibility(false);

	if (IsValid(ThrowableManager))
	{
		ThrowableManager->OnLockOnTargetChanged.AddUObject(this, &ALockOnMarker::HandleTargetChanged);
	}
}

void ALockOnMarker::HandleTargetChanged(AActor* NewTarget)
{
	Target = NewTarget;
	const bool bShow = IsValid(NewTarget);

	if (bShow)
	{
		SetActorLocation(NewTarget->GetActorLocation() + Offset);
	}
	Marker->SetVisibility(bShow);
	SetActorTickEnabled(bShow);
}

void ALockOnMarker::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	//対象が消えた場合は非表示にする
	if (!Target.IsValid())
	{
		HandleTargetChanged(nullptr);
		return;
	}
	SetActorLocation(Target->GetActorLocation() + Offset);
}