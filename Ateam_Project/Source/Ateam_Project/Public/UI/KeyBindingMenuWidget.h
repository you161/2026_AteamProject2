#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Input/KeyBindingTypes.h"
#include "KeyBindingMenuWidget.generated.h"

class UButton;
class UScrollBox;
class UKeyBindingRowWidget;
class UKeyCaptureWidget;
class UKeyBindingSubsystem;

/**
 * キー割り当て変更の一覧画面
 */
UCLASS()
class ATEAM_PROJECT_API UKeyBindingMenuWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	//一覧を作り直す
	void RefreshBindingList();
	//Subsystemを取得する
	UKeyBindingSubsystem* GetKeyBindingSubsystem() const;

	//行の変更ボタンが押された時
	void HandleRebindRequested(FName MappingName, EKeyBindingSlot BindingSlot);
	//キーが入力された時
	void HandleKeyCaptured(const FKey& Key);

	UFUNCTION()
	void OnBackClicked();

	UFUNCTION()
	void OnResetClicked();

private:
	//行ウィジェットのクラス
	UPROPERTY(EditDefaultsOnly, Category = "UI", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<UKeyBindingRowWidget> RowClass;

	//キー入力待ち画面のクラス
	UPROPERTY(EditDefaultsOnly, Category = "UI", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<UKeyCaptureWidget> CaptureClass;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UScrollBox> BindingListBox = nullptr;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> BackButton = nullptr;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> ResetButton = nullptr;

	//変更待ちのマッピング名
	FName PendingMappingName;
	//変更待ちのスロット
	EKeyBindingSlot PendingSlot = EKeyBindingSlot::First;
};