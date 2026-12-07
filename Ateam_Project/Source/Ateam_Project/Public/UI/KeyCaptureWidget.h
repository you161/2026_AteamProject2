#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "InputCoreTypes.h"
#include "KeyCaptureWidget.generated.h"

//キーが押された時に通知するデリゲート
DECLARE_MULTICAST_DELEGATE_OneParam(FOnKeyCaptured, const FKey&);

/**
 * キーを押してくださいの画面,押されたキーを通知する
 */
UCLASS()
class ATEAM_PROJECT_API UKeyCaptureWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	//キーが押された時に呼ばれるデリゲート
	FOnKeyCaptured OnKeyCaptured;

protected:
	virtual void NativeConstruct() override;
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
};