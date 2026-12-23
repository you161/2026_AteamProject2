
#include "Enemy/EnemyAnimation.h"
#include "Kismet/GameplayStatics.h"
#include "Enemy/EnemyActor.h"

UEnemyAnimation::UEnemyAnimation()
{

}

void UEnemyAnimation::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	EnemyActor = Cast<AEnemyActor>(UGameplayStatics::GetActorOfClass(GetWorld(), AEnemyActor::StaticClass()));
	if (IsValid(EnemyActor))
	{
		EnemyActor->OnEnemyDamaged.AddUObject(this, &UEnemyAnimation::HandleDamaged);
	}

}

void UEnemyAnimation::NativeUninitializeAnimation()
{
	if (IsValid(EnemyActor))
	{
		EnemyActor->OnEnemyDamaged.RemoveAll(this);
	}

	Super::NativeUninitializeAnimation();
}

void UEnemyAnimation::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

}

void UEnemyAnimation::HandleDamaged()
{
	if (IsValid(DamagedMontage) && !Montage_IsPlaying(DamagedMontage))
	{
		Montage_Play(DamagedMontage);
	}
}