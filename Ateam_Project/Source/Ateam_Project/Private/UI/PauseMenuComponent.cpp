#include "UI/PauseMenuComponent.h"

#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Input/InputReceiver.h"
#include "Input/InputManager.h"
#include "UI/PauseMenuWidget.h"

void UPauseMenuComponent::BeginPlay()
{
	Super::BeginPlay();

	//ポーズ入力の通知を購読する
	AInputReceiver* Receiver = Cast<AInputReceiver>(GetOwner());

	if (!IsValid(Receiver))
	{
		UE_LOG(LogTemp, Error, TEXT("PauseMenuComponent must be attached to InputReceiver."));
		return;
	}

	Receiver->GetInputManager()->OnPause.AddUObject(this, &UPauseMenuComponent::TogglePauseMenu);
}

void UPauseMenuComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (AInputReceiver* Receiver = Cast<AInputReceiver>(GetOwner()))
	{
		Receiver->GetInputManager()->OnPause.RemoveAll(this);
	}

	Super::EndPlay(EndPlayReason);
}

//ポーズメニューの開閉を切り替える
void UPauseMenuComponent::TogglePauseMenu()
{
	if (IsValid(PauseMenuInstance) && PauseMenuInstance->IsInViewport())
	{
		ClosePauseMenu();
	}
	else
	{
		OpenPauseMenu();
	}
}

//ポーズメニューを開く
void UPauseMenuComponent::OpenPauseMenu()
{
	APlayerController* PC = Cast<APlayerController>(GetOwner());

	if (!IsValid(PC))
	{
		return;
	}

	if (PauseMenuClass == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("PauseMenuClass is not set in PauseMenuComponent."));
		return;
	}

	if (!IsValid(PauseMenuInstance))
	{
		PauseMenuInstance = CreateWidget<UPauseMenuWidget>(PC, PauseMenuClass);
	}

	if (!IsValid(PauseMenuInstance))
	{
		return;
	}

	//ポーズ中に押しっぱなしだった入力が残らないようにリセットする
	if (AInputReceiver* Receiver = Cast<AInputReceiver>(PC))
	{
		Receiver->GetInputManager()->ResetInputs();
	}

	PauseMenuInstance->AddToViewport();
	UGameplayStatics::SetGamePaused(this, true);

	//マウス操作用にUIも受け付けるモードにする
	FInputModeGameAndUI InputMode;
	InputMode.SetWidgetToFocus(PauseMenuInstance->TakeWidget());
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	InputMode.SetHideCursorDuringCapture(false);
	PC->SetInputMode(InputMode);
	PC->SetShowMouseCursor(true);
}

//ポーズメニューを閉じてゲームを再開する
void UPauseMenuComponent::ClosePauseMenu()
{
	APlayerController* PC = Cast<APlayerController>(GetOwner());

	if (!IsValid(PC))
	{
		return;
	}

	if (IsValid(PauseMenuInstance))
	{
		PauseMenuInstance->RemoveFromParent();
	}

	UGameplayStatics::SetGamePaused(this, false);

	//再開直後に入力が残らないようにリセットする
	if (AInputReceiver* Receiver = Cast<AInputReceiver>(PC))
	{
		Receiver->GetInputManager()->ResetInputs();
	}

	PC->SetInputMode(FInputModeGameOnly());
	PC->SetShowMouseCursor(false);
}