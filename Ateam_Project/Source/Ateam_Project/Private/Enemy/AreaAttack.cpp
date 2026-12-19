#include "Enemy/AreaAttack.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"
#include "Enemy/EnemyManager.h"

DEFINE_LOG_CATEGORY_STATIC(LogAreaAttack, Log, All);

namespace
{
	//PlaneとCubeの元の一辺の長さ
	constexpr float BasicMeshSize = 100.0f;

	//地面とのちらつきを防ぐ高さ
	constexpr float WarningHeightOffset = 1.0f;
}

AAreaAttack::AAreaAttack()
{
	PrimaryActorTick.bCanEverTick = true;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	//エンジンのPlaneとCubeを初期値にする
	static ConstructorHelpers::FObjectFinder<UStaticMesh> PlaneMesh(TEXT("/Engine/BasicShapes/Plane.Plane"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	WarningMesh = PlaneMesh.Object;
	AttackMesh = CubeMesh.Object;
}

void AAreaAttack::BeginPlay()
{
	Super::BeginPlay();

	EnemyManager = Cast<AEnemyManager>(GetOwner());
	if (!IsValid(EnemyManager))
	{
		UE_LOG(LogTemp, Warning, TEXT("EnemyManager is null in AttackZone."));
	}
}

void AAreaAttack::SetParameters(
	const TArray<FAreaAttackLocationList>& InAttackLocations,
	const TArray<FVector>& InAttackLocationSizes,
	EAreaAttackPattern InAttackPattern,
	int32 InAttackLocationIndex,
	float InWarningTime,
	float InAttackTime
)
{
	AttackLocations = InAttackLocations;
	AttackLocationSizes = InAttackLocationSizes;
	AttackPattern = InAttackPattern;
	AttackLocationIndex = InAttackLocationIndex;
	WarningTime = InWarningTime;
	AttackTime = InAttackTime;

	StartWarning();
}

void AAreaAttack::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (Phase == EAreaAttackPhase::Warning)
	{
		ElapsedTime += DeltaTime;
		UpdateWarning();

		if (ElapsedTime >= WarningTime)
		{
			StartAttack();
		}
	}
	else if (Phase == EAreaAttackPhase::Attack)
	{
		ElapsedTime += DeltaTime;
		CheckHit();

		if (ElapsedTime >= AttackTime)
		{
			Destroy();
		}
	}
}

const AActor* AAreaAttack::GetTargetActor() const
{
	//外側の配列はパターン、内側の配列は場所番号で選ぶ
	const int32 PatternIndex = static_cast<int32>(AttackPattern);
	if (!AttackLocations.IsValidIndex(PatternIndex) || !AttackLocations[PatternIndex].Locations.IsValidIndex(AttackLocationIndex))
	{
		return nullptr;
	}

	return AttackLocations[PatternIndex].Locations[AttackLocationIndex];
}

FVector AAreaAttack::GetAttackSize() const
{
	const int32 PatternIndex = static_cast<int32>(AttackPattern);
	return AttackLocationSizes.IsValidIndex(PatternIndex) ? AttackLocationSizes[PatternIndex] : FVector::ZeroVector;
}

void AAreaAttack::StartWarning()
{
	const AActor* TargetActor = GetTargetActor();
	if (!IsValid(TargetActor) || GetAttackSize().IsZero())
	{
		UE_LOG(LogAreaAttack, Warning, TEXT("AttackLocations or AttackLocationSizes is not set."));
		Destroy();
		return;
	}

	const FVector Location = TargetActor->GetActorLocation() + FVector(0.0f, 0.0f, WarningHeightOffset);
	UStaticMeshComponent* Warning = CreateMesh(WarningMesh, WarningMaterial, Location);
	Warning->SetWorldScale3D(FVector::ZeroVector);
	WarningComponents.Add(Warning);

	ElapsedTime = 0.0f;
	bHasDamaged = false;
	Phase = EAreaAttackPhase::Warning;
}

void AAreaAttack::UpdateWarning()
{
	const float Alpha = WarningTime > 0.0f ? FMath::Clamp(ElapsedTime / WarningTime, 0.0f, 1.0f) : 1.0f;
	const FVector Scale = GetAttackSize() / BasicMeshSize;

	for (UStaticMeshComponent* Warning : WarningComponents)
	{
		Warning->SetWorldScale3D(FVector(Scale.X * Alpha, Scale.Y * Alpha, 1.0f));
	}
}

void AAreaAttack::StartAttack()
{
	for (UStaticMeshComponent* Warning : WarningComponents)
	{
		Warning->DestroyComponent();
	}
	WarningComponents.Reset();

	ElapsedTime = 0.0f;
	Phase = EAreaAttackPhase::Attack;

	const AActor* TargetActor = GetTargetActor();
	if (!IsValid(TargetActor))
	{
		return;
	}

	//底面が地面に来るように、高さの半分だけ上げる
	const FVector Size = GetAttackSize();
	const FVector Location = TargetActor->GetActorLocation() + FVector(0.0f, 0.0f, Size.Z * 0.5f);
	UStaticMeshComponent* Attack = CreateMesh(AttackMesh, AttackMaterial, Location);
	Attack->SetWorldScale3D(Size / BasicMeshSize);

	//Pawnとの重なりだけを調べる
	Attack->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Attack->SetCollisionResponseToAllChannels(ECR_Ignore);
	Attack->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	Attack->SetGenerateOverlapEvents(true);
	Attack->UpdateOverlaps();
	AttackComponents.Add(Attack);
}

void AAreaAttack::CheckHit()
{
	//1回の攻撃でダメージは1度だけ
	if (bHasDamaged)
	{
		return;
	}

	for (const UStaticMeshComponent* Attack : AttackComponents)
	{
		TArray<AActor*> OverlapActors = {};
		Attack->GetOverlappingActors(OverlapActors);

		for (const AActor* OverlapActor : OverlapActors)
		{
			if (OverlapActor->ActorHasTag(TEXT("Player")))
			{
				bHasDamaged = true;

				if (IsValid(EnemyManager))
				{
					EnemyManager->NotifyHitPlayer(EEnemyAttackType::Normal);
				}

				return;
			}
		}
	}
}

UStaticMeshComponent* AAreaAttack::CreateMesh(UStaticMesh* Mesh, UMaterialInterface* Material, const FVector& Location)
{
	UStaticMeshComponent* Component = NewObject<UStaticMeshComponent>(this);
	Component->SetupAttachment(RootComponent);
	Component->SetStaticMesh(Mesh);
	Component->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	if (IsValid(Material))
	{
		Component->SetMaterial(0, Material);
	}

	Component->RegisterComponent();
	Component->SetWorldLocation(Location);
	return Component;
}