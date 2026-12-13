#include "Component/BombBlinkComponent.h"
#include "Components/MeshComponent.h"
#include "GameFramework/Actor.h"
#include "Materials/MaterialInstanceDynamic.h"

namespace
{
	constexpr float BlinkMaxValue = 1.0f;
	constexpr float BlinkMinValue = 0.0f;
	constexpr float CycleAngle = UE_TWO_PI;
}

UBombBlinkComponent::UBombBlinkComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
}

void UBombBlinkComponent::BeginPlay()
{
	Super::BeginPlay();

	const AActor* OwnerActor = GetOwner();
	if (!IsValid(OwnerActor))
	{
		return;
	}

	TArray<UMeshComponent*> Meshes = {};
	OwnerActor->GetComponents<UMeshComponent>(Meshes);

	for (UMeshComponent* Mesh : Meshes)
	{
		const int32 NumMaterials = Mesh->GetNumMaterials();
		for (int32 Index = 0; Index < NumMaterials; ++Index)
		{
			UMaterialInstanceDynamic* Dynamic = Mesh->CreateAndSetMaterialInstanceDynamic(Index);
			if (Dynamic == nullptr)
			{
				continue;
			}

			Dynamic->SetVectorParameterValue(BlinkColorParamName, BlinkColor);
			Dynamic->SetScalarParameterValue(BlinkParamName, BlinkMinValue);
			DynamicMaterials.Add(Dynamic);
		}
	}
}

void UBombBlinkComponent::StartBlink(float Duration)
{
	TotalDuration = FMath::Max(Duration, KINDA_SMALL_NUMBER);
	Elapsed = 0.0f;
	Phase = 0.0f;
	bIsPlaying = true;
	SetComponentTickEnabled(true);
}

void UBombBlinkComponent::StopBlink()
{
	bIsPlaying = false;
	SetBlinkValue(BlinkMinValue);
	SetComponentTickEnabled(false);
}

void UBombBlinkComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!bIsPlaying)
	{
		return;
	}

	Elapsed += DeltaTime;

	//経過割合に応じて点滅の速さを上げる
	const float Alpha = FMath::Clamp(Elapsed / TotalDuration, 0.0f, 1.0f);
	const float Speed = FMath::Lerp(StartSpeed, EndSpeed, Alpha);

	//角度を積算する(速さを変えても波形が連続する)
	Phase += DeltaTime * Speed * CycleAngle;

	//Cosの波を0〜1に変換する
	const float Wave = (FMath::Cos(Phase) + 1.0f) * 0.5f;
	SetBlinkValue(FMath::Lerp(BlinkMinValue, BlinkMaxValue, Wave));
}

void UBombBlinkComponent::SetBlinkValue(float Value)
{
	for (UMaterialInstanceDynamic* Dynamic : DynamicMaterials)
	{
		if (Dynamic != nullptr)
		{
			Dynamic->SetScalarParameterValue(BlinkParamName, Value);
		}
	}
}