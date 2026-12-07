#include "UI/KeyCaptureWidget.h"

void UKeyCaptureWidget::NativeConstruct()
{
	Super::NativeConstruct();

	//キー入力を受け取るためにフォーカスを取る
	SetKeyboardFocus();
}

//キーボード・ゲームパッドのボタン入力
FReply UKeyCaptureWidget::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	const FKey Key = InKeyEvent.GetKey();

	//Escはキャンセル
	if (Key != EKeys::Escape)
	{
		OnKeyCaptured.Broadcast(Key);
	}

	RemoveFromParent();
	return FReply::Handled();
}

//マウスボタン入力
FReply UKeyCaptureWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	OnKeyCaptured.Broadcast(InMouseEvent.GetEffectingButton());

	RemoveFromParent();
	return FReply::Handled();
}