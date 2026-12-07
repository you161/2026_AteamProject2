#include "UI/PauseMenuWidget.h"
#include "Components/Button.h"
#include "UI/PauseMenuComponent.h"

void UPauseMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (IsValid(ResumeButton))
	{
		ResumeButton->OnClicked.AddDynamic(this, &UPauseMenuWidget::OnResumeClicked);
	}
}

void UPauseMenuWidget::OnResumeClicked()
{
	if (APlayerController* PC = GetOwningPlayer())
	{
		if (UPauseMenuComponent* Component = PC->FindComponentByClass<UPauseMenuComponent>())
		{
			Component->ClosePauseMenu();
		}
	}
}