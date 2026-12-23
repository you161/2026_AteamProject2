#include "Throwable/ThrowableObject.h"
#include "Throwable/ThrowableObjectData.h"
#include "Throwable/ThrowableManager.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Component/BombBlinkComponent.h"
#include "Player/PlayerPawn.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"


namespace
{
	//当たり判定の初期半径
	constexpr float DefaultCollisionRadius = 150.0f;
	//投擲オブジェクトが使うコリジョンプロファイル名
	const FName ThrowableCollisionProfile(TEXT("OverlapAllDynamic"));
}

AThrowableObject::AThrowableObject()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	//SphereCollisionを生成してルートにする
	SphereCollision = CreateDefaultSubobject<USphereComponent>(TEXT("SphereCollision"));
	SetRootComponent(SphereCollision);
	SphereCollision->InitSphereRadius(DefaultCollisionRadius);
	SphereCollision->SetCollisionProfileName(ThrowableCollisionProfile);
	SphereCollision->SetCollisionResponseToAllChannels(ECR_Overlap);
	SphereCollision->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Block);

	//メッシュを生成してルートにアタッチする
	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	MeshComponent->SetupAttachment(SphereCollision);
	//当たり判定はSphereCollisionが担当するのでメッシュ側は無効にする
	MeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	BlinkComponent = CreateDefaultSubobject<UBombBlinkComponent>(TEXT("BlinkComponent"));
}

void AThrowableObject::BeginPlay()
{
	Super::BeginPlay();

	SphereCollision->OnComponentBeginOverlap.AddDynamic(this, &AThrowableObject::OnOverlap);
	CurrentState = EThrowableState::Pickable;
	ElapsedTime = 0.0f;
	bCanCountElapsedTime = false;
	bBlinkStarted = false;
	bHasExploded = false;
	bIsLanded = false;
}

//持ったまま爆発した場合もマーカーを消す
void AThrowableObject::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	UpdateLockOnNotify(nullptr);
	Super::EndPlay(EndPlayReason);
}

void AThrowableObject::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (IsValid(ThrowableData) && CurrentState == EThrowableState::Held)
	{
		//持っている間はロックオンを更新する
		LockOn.Update(this, GetActorLocation(), ThrowableData->LockOnRange, ThrowableData->TargetTag);
		UpdateLockOnNotify(LockOn.GetTarget());
	}

	if (bCanCountElapsedTime)
	{
		CountElapsedTime(DeltaTime);
	}

	UpdateThrownMovement(DeltaTime);
}

//生成時にマネージャーをセットする
void AThrowableObject::SetThrowableManager(AThrowableManager* InManager)
{
	ThrowableManager = InManager;
}

//生成時にエフェクトマネージャーをセットする
void AThrowableObject::SetEffectManager(AEffectManager* AEffectManager)
{
	EffectManager = AEffectManager;
}

//持たれた時の処理
void AThrowableObject::OnPickedUp(AActor* Holder)
{
	if (CurrentState != EThrowableState::Pickable || !IsValid(Holder))
	{
		return;
	}

	if (!IsValid(ThrowableData))
	{
		UE_LOG(LogThrowable, Error, TEXT("ThrowableData is null in AThrowableObject::OnPickedUp"));
		return;
	}

	CurrentState = EThrowableState::Held;
	HolderPawn = Cast<APlayerPawn>(Holder);
	SetActorTickEnabled(true);
	bCanCountElapsedTime = true;

	//プレイヤーにアタッチ
	AttachToActor(Holder, FAttachmentTransformRules::SnapToTargetNotIncludingScale);
	SetActorRelativeRotation(FRotator::ZeroRotator);
	SetActorLocation(Holder->GetActorLocation() + ThrowableData->Offset);
}

//投げられた時の処理
void AThrowableObject::OnThrown(const FVector& Direction)
{
	if (CurrentState != EThrowableState::Held)
	{
		return;
	}

	if (!IsValid(ThrowableData))
	{
		UE_LOG(LogThrowable, Error, TEXT("ThrowableData is null in AThrowableObject::OnThrown"));
		return;
	}

	//アタッチを外す
	DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);

	CurrentState = EThrowableState::Thrown;
	HolderPawn.Reset();
	bCanCountElapsedTime = false;

	AActor* Target = LockOn.GetTarget();

	if (IsValid(Target))
	{
		//ロックオン中
		const FVector AimLocation = Target->GetActorLocation() + FVector(0.0f, 0.0f, ThrowableData->AimHeightOffset);
		CurrentVelocity = CalcArcVelocity(AimLocation);
	}
	else
	{
		//ロックオンなし
		const FVector Forward = Direction.GetSafeNormal2D();
		const float Rad = FMath::DegreesToRadians(ThrowableData->ThrowPitch);
		const FVector LaunchDir = Forward * FMath::Cos(Rad) + FVector::UpVector * FMath::Sin(Rad);
		CurrentVelocity = LaunchDir * ThrowableData->MoveSpeed;
	}

	LockOn.Reset();
	UpdateLockOnNotify(nullptr);

	//投げた時点ですでに敵と重なっていたらヒット扱いにする
	TArray<AActor*> OverlappingActors;
	SphereCollision->GetOverlappingActors(OverlappingActors);

	for (AActor* Actor : OverlappingActors)
	{
		if (IsValid(Actor) && Actor->ActorHasTag(ThrowableData->TargetTag))
		{
			Explode(false);
			return;
		}
	}
}

//投げられて指定方向に飛んでいく処理
void AThrowableObject::UpdateThrownMovement(float DeltaTime)
{
	if (CurrentState != EThrowableState::Thrown || bIsLanded)
	{
		return;
	}

	if (!IsValid(ThrowableData))
	{
		UE_LOG(LogThrowable, Error, TEXT("ThrowableData is null in AThrowableObject::UpdateThrownMovement"));
		return;
	}

	CurrentVelocity.Z -= ThrowableData->Gravity * DeltaTime;

	FHitResult Hit;
	AddActorWorldOffset(CurrentVelocity * DeltaTime, true, &Hit);

	if (Hit.bBlockingHit)
	{
		bIsLanded = true;
		CurrentVelocity = FVector::ZeroVector;
		bCanCountElapsedTime = true;
	}
}

//指定位置に到達する放物線の初速を計算する
FVector AThrowableObject::CalcArcVelocity(const FVector& TargetLocation) const
{
	const FVector Delta = TargetLocation - GetActorLocation();
	const FVector DeltaXY(Delta.X, Delta.Y, 0.0f);

	//水平方向はMoveSpeedで進むものとして、飛行時間を決める
	const float Speed = FMath::Max(ThrowableData->MoveSpeed, 1.0f);
	const float FlightTime = FMath::Max(DeltaXY.Size() / Speed, 0.1f);
	const float Gravity = ThrowableData->Gravity;

	//水平速度
	FVector Velocity = DeltaXY / FlightTime;
	//FlightTime後にちょうど目標の高さになる垂直速度
	Velocity.Z = (Delta.Z + 0.5f * Gravity * FlightTime * FlightTime) / FlightTime;

	return Velocity;
}

//爆発処理
void AThrowableObject::Explode(bool bIsTimeUp)
{
	if (bHasExploded || !IsValid(ThrowableData))
	{
		return;
	}
	bHasExploded = true;

	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_Pawn));
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_WorldDynamic));

	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Add(this);

	TArray<AActor*> HitActors;
	UKismetSystemLibrary::SphereOverlapActors(
		this, GetActorLocation(), ThrowableData->ExplosionRadius,
		ObjectTypes, nullptr, ActorsToIgnore, HitActors);

	//敵がいれば1回だけ通知する
	for (const AActor* Actor : HitActors)
	{
		if (IsValid(Actor) && Actor->ActorHasTag(ThrowableData->TargetTag))
		{
			if (IsValid(ThrowableManager))
			{
				ThrowableManager->NotifyHitEnemy();
			}
			break;
		}
	}

	//時間切れの爆発は、範囲内のプレイヤーもダメージを受ける
	if (bIsTimeUp && IsValid(ThrowableManager))
	{
		for (const AActor* Actor : HitActors)
		{
			if (IsValid(Actor) && Actor->IsA<APlayerPawn>())
			{
				ThrowableManager->NotifyExplosionHitPlayer(ThrowableData->ExplosionSelfDamage);
				break;
			}
		}
	}

	if (IsValid(EffectManager))
	{
		EffectManager->PlayEffect(EEffectType::ObjectCollect, GetActorLocation());
	}

	SetActorEnableCollision(false);
	Destroy();
}

void AThrowableObject::UpdateLockOnNotify(AActor* NewTarget)
{
	if (NotifiedTarget.Get() == NewTarget)
	{
		return;
	}

	NotifiedTarget = NewTarget;

	if (IsValid(ThrowableManager))
	{
		ThrowableManager->NotifyLockOnTargetChanged(NewTarget);
	}
}

void AThrowableObject::CountElapsedTime(float DeltaTime)
{
	ElapsedTime += DeltaTime;
	if (!IsValid(ThrowableData))
	{
		UE_LOG(LogThrowable, Error, TEXT("ThrowableData is null in AThrowableObject::CountElapsedTime"));
		return;
	}

	//生存時間がMaxHoldTimeを超えたら消す
	if (ElapsedTime >= ThrowableData->MaxHoldTime)
	{
		Explode(true);
		return;
	}

	//残り時間が少なくなったら点滅を開始する
	const float Remaining = ThrowableData->MaxHoldTime - ElapsedTime;
	if (!bBlinkStarted && Remaining <= ThrowableData->BlinkStartTime)
	{
		bBlinkStarted = true;
		BlinkComponent->StartBlink(Remaining);
	}
}

//他のアクタと重なった時に呼ばれる
void AThrowableObject::OnOverlap(
	UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult
)
{
	if (!IsValid(OtherActor))
	{
		return;
	}

	if (!IsValid(ThrowableData))
	{
		UE_LOG(LogThrowable, Error, TEXT("ThrowableData is null in AThrowableObject::OnOverlap"));
		return;
	}

	//投げられている間に敵と重なったら当たったことを通知して消える
	if (CurrentState == EThrowableState::Thrown && OtherActor->ActorHasTag(ThrowableData->TargetTag))
	{
		Explode(false);
	}
}