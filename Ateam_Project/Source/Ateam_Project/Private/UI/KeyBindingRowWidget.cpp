#include "UI/KeyBindingRowWidget.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"

void UKeyBindingRowWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (IsValid(FirstKeyButton))
	{
		FirstKeyButton->OnClicked.AddDynamic(this, &UKeyBindingRowWidget::OnFirstClicked);
	}

	if (IsValid(SecondKeyButton))
	{
		SecondKeyButton->OnClicked.AddDynamic(this, &UKeyBindingRowWidget::OnSecondClicked);
	}
}

//表示内容を設定する
void UKeyBindingRowWidget::Setup(const FKeyBindingEntry& Entry)
{
	MappingName = Entry.MappingName;

	if (IsValid(ActionNameText))
	{
		ActionNameText->SetText(Entry.DisplayName);
	}

	if (IsValid(FirstKeyText))
	{
		FirstKeyText->SetText(GetKeyText(Entry.FirstKey));
	}

	if (IsValid(SecondKeyText))
	{
		SecondKeyText->SetText(GetKeyText(Entry.SecondKey));
	}
}

void UKeyBindingRowWidget::OnFirstClicked()
{
	OnRebindRequested.Broadcast(MappingName, EKeyBindingSlot::First);
}

void UKeyBindingRowWidget::OnSecondClicked()
{
	OnRebindRequested.Broadcast(MappingName, EKeyBindingSlot::Second);
}

//キーの表示名を取得する
FText UKeyBindingRowWidget::GetKeyText(const FKey& Key) const
{
	return Key.IsValid() ? Key.GetDisplayName() : FText::FromString(TEXT("---"));
}