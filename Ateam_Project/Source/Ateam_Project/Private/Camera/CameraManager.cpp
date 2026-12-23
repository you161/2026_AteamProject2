
#include "Camera/CameraManager.h"
#include "Input/InputManager.h"
#include "Input/InputReceiver.h"
#include "Player/PlayerData.h"

ACameraManager::ACameraManager()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ACameraManager::BeginPlay()
{
    Super::BeginPlay();

    InitializeInputManager();

    if (!IsValid(CameraActor) || !IsValid(PlayerActor))
    {
        UE_LOG(LogTemp, Warning, TEXT("CameraActor or PlayerActor is not set."));
        SetActorTickEnabled(false);
        return;
    }

    LastPlayerLocation = PlayerActor->GetActorLocation();
}

void ACameraManager::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    UpdateLocation();
    ZoomCamera();
}

void ACameraManager::ZoomCamera()
{
    if (!IsValid(InputManager))
    {
        InitializeInputManager();
        return;
    }

    const float ZoomInput = InputManager->GetCameraZoomInput();
    if (FMath::IsNearlyZero(ZoomInput))
    {
        return;
    }

    const FVector PlayerLocation = PlayerActor->GetActorLocation();
    const FVector Offset = CameraActor->GetActorLocation() - PlayerLocation;
    const float NewDistance = FMath::Clamp(
        Offset.Size() - ZoomInput * ZoomSpeed * GetWorld()->GetDeltaSeconds(),
        MinDistance, MaxDistance);

    CameraActor->SetActorLocation(PlayerLocation + Offset.GetSafeNormal() * NewDistance);
}

void ACameraManager::UpdateLocation()
{
    const FVector PlayerLocation = PlayerActor->GetActorLocation();

    //範囲内に丸めた座標の差分だけ動かす
    const FVector Delta =
        PlayerLocation.BoundToBox(MinLocation, MaxLocation) - LastPlayerLocation.BoundToBox(MinLocation, MaxLocation);

    CameraActor->AddActorWorldOffset(Delta);
    LastPlayerLocation = PlayerLocation;
}

//InputManagerを初期化する関数
void ACameraManager::InitializeInputManager()
{
    if (AInputReceiver* InputReceiver = Cast<AInputReceiver>(GetWorld()->GetFirstPlayerController()))
    {
        InputManager = InputReceiver->GetInputManager();
    }
}