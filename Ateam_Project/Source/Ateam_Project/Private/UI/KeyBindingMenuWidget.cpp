#include "UI/KeyBindingMenuWidget.h"

#include "Components/Button.h"
#include "Components/ScrollBox.h"
#include "Input/KeyBindingSubsystem.h"
#include "UI/KeyBindingRowWidget.h"
#include "UI/KeyCaptureWidget.h"

void UKeyBindingMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (IsValid(BackButton))
	{
		BackButton->OnClicked.AddDynamic(this, &UKeyBindingMenuWidget::OnBackClicked);
	}

	if (IsValid(ResetButton))
	{
		ResetButton->OnClicked.AddDynamic(this, &UKeyBindingMenuWidget::OnResetClicked);
	}

	//割り当てが変わったら一覧を作り直す
	if (UKeyBindingSubsystem* Subsystem = GetKeyBindingSubsystem())
	{
		Subsystem->OnKeyBindingChanged.AddUObject(this, &UKeyBindingMenuWidget::RefreshBindingList);
	}

	RefreshBindingList();
}

void UKeyBindingMenuWidget::NativeDestruct()
{
	if (UKeyBindingSubsystem* Subsystem = GetKeyBindingSubsystem())
	{
		Subsystem->OnKeyBindingChanged.RemoveAll(this);
	}

	Super::NativeDestruct();
}

//Subsystemを取得する
UKeyBindingSubsystem* UKeyBindingMenuWidget::GetKeyBindingSubsystem() const
{
	ULocalPlayer* LocalPlayer = GetOwningLocalPlayer();

	if (!IsValid(LocalPlayer))
	{
		return nullptr;
	}

	return LocalPlayer->GetSubsystem<UKeyBindingSubsystem>();
}

//一覧を作り直す
void UKeyBindingMenuWidget::RefreshBindingList()
{
	UKeyBindingSubsystem* Subsystem = GetKeyBindingSubsystem();

	if (!IsValid(Subsystem))
	{
		UE_LOG(LogTemp, Error, TEXT("[KeyBinding] Subsystem is null."));
		return;
	}

	if (!IsValid(BindingListBox))
	{
		UE_LOG(LogTemp, Error, TEXT("[KeyBinding] BindingListBox is null."));
		return;
	}

	if (RowClass == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("[KeyBinding] RowClass is not set in WBP_KeyBindingMenu."));
		return;
	}

	BindingListBox->ClearChildren();

	const TArray<FKeyBindingEntry> Entries = Subsystem->GetBindingEntries();

	for (const FKeyBindingEntry& Entry : Subsystem->GetBindingEntries())
	{
		UKeyBindingRowWidget* Row = CreateWidget<UKeyBindingRowWidget>(GetOwningPlayer(), RowClass);

		if (!IsValid(Row))
		{
			continue;
		}

		BindingListBox->AddChild(Row);
		Row->Setup(Entry);
		Row->OnRebindRequested.AddUObject(this, &UKeyBindingMenuWidget::HandleRebindRequested);
	}
}

//行の変更ボタンが押された時
void UKeyBindingMenuWidget::HandleRebindRequested(FName MappingName, EKeyBindingSlot BindingSlot)
{
	if (CaptureClass == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("CaptureClass is not set in KeyBindingMenuWidget."));
		return;
	}

	UKeyCaptureWidget* Capture = CreateWidget<UKeyCaptureWidget>(GetOwningPlayer(), CaptureClass);

	if (!IsValid(Capture))
	{
		return;
	}

	PendingMappingName = MappingName;
	PendingSlot = BindingSlot;

	Capture->OnKeyCaptured.AddUObject(this, &UKeyBindingMenuWidget::HandleKeyCaptured);
	Capture->AddToViewport(200);
}

//キーが入力された時
void UKeyBindingMenuWidget::HandleKeyCaptured(const FKey& Key)
{
	if (UKeyBindingSubsystem* Subsystem = GetKeyBindingSubsystem())
	{
		//成功すれば OnKeyBindingChanged 経由で一覧が更新される
		Subsystem->Rebind(PendingMappingName, PendingSlot, Key);
	}
}

void UKeyBindingMenuWidget::OnBackClicked()
{
	RemoveFromParent();
}

void UKeyBindingMenuWidget::OnResetClicked()
{
	if (UKeyBindingSubsystem* Subsystem = GetKeyBindingSubsystem())
	{
		Subsystem->ResetToDefault();
	}
}