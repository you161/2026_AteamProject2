#include "Throwable/ThrowableObject.h"
#include "Components/SphereComponent.h"
#include "Throwable/ThrowableObjectData.h"
#include "Throwable/ThrowableManager.h"
#include "Player/PlayerPawn.h"
#include "Enemy/EnemyActor.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"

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
	SphereCollision->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
	SphereCollision->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Block);

	//メッシュを生成してルートにアタッチする
	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	MeshComponent->SetupAttachment(SphereCollision);
	//当たり判定はSphereCollisionが担当するのでメッシュ側は無効にする
	MeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AThrowableObject::BeginPlay()
{
	Super::BeginPlay();

	SphereCollision->OnComponentBeginOverlap.AddDynamic(this, &AThrowableObject::OnOverlap);
	CurrentState = EThrowableState::Pickable;
}

void AThrowableObject::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (CurrentState == EThrowableState::Held)
	{
		ElapsedTime += DeltaTime;

		if (!IsValid(ThrowableData))
		{
			UE_LOG(LogThrowable, Error, TEXT("ThrowableData is null in AThrowableObject::Tick"));
			return;
		}

		//生存時間がMaxHoldTimeを超えたら消す
		if (ElapsedTime >= ThrowableData->MaxHoldTime)
		{
			Destroy();
			return;
		}
	}

	UpdateThrownMovement(DeltaTime);
}

//生成時にマネージャーをセットする
void AThrowableObject::SetThrowableManager(AThrowableManager* InManager)
{
	ThrowableManager = InManager;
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

	const FVector Forward = Direction.GetSafeNormal2D();
	const float Rad = FMath::DegreesToRadians(ThrowableData->ThrowPitch);
	const FVector LaunchDir = Forward * FMath::Cos(Rad) + FVector::UpVector * FMath::Sin(Rad);

	CurrentVelocity = LaunchDir * ThrowableData->MoveSpeed;

	//投げた時点ですでに敵と重なっていたらヒット扱いにする
	TArray<AActor*> OverlappingActors;
	SphereCollision->GetOverlappingActors(OverlappingActors, AEnemyActor::StaticClass());

	if (!OverlappingActors.IsEmpty())
	{
		HitEnemy();
	}
}

//投げられて指定方向に飛んでいく処理
void AThrowableObject::UpdateThrownMovement(float DeltaTime)
{
	if (CurrentState != EThrowableState::Thrown)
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
		AActor* HitActor = Hit.GetActor();
		if (IsValid(HitActor) && HitActor->IsA<AEnemyActor>())
		{
			HitEnemy();
		}
		else
		{
			Destroy();
		}
		return;
	}
}

//敵に当たった時の処理
void AThrowableObject::HitEnemy()
{
	if (IsValid(ThrowableManager))
	{
		ThrowableManager->NotifyHitEnemy();
	}

	//同じフレームに複数回当たらないようにする
	SetActorEnableCollision(false);
	Destroy();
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

	//投げられている間に敵と重なったら当たったことを通知して消える
	if (CurrentState == EThrowableState::Thrown && OtherActor->IsA<AEnemyActor>())
	{
		HitEnemy();
		return;
	}
}