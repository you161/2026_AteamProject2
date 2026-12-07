#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Input/KeyBindingTypes.h"
#include "KeyBindingRowWidget.generated.h"

class UButton;
class UTextBlock;

//変更ボタンが押された時に通知するデリゲート
DECLARE_MULTICAST_DELEGATE_TwoParams(FOnRebindRequested, FName, EKeyBindingSlot);

/**
 * キー割り当ての1行分のウィジェット
 */
UCLASS()
class ATEAM_PROJECT_API UKeyBindingRowWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	//表示内容を設定する
	void Setup(const FKeyBindingEntry& Entry);

	//変更ボタンが押された時に呼ばれるデリゲート
	FOnRebindRequested OnRebindRequested;

protected:
	virtual void NativeConstruct() override;

private:
	UFUNCTION()
	void OnFirstClicked();

	UFUNCTION()
	void OnSecondClicked();

	//キーの表示名を取得する
	FText GetKeyText(const FKey& Key) const;

private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ActionNameText = nullptr;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> FirstKeyButton = nullptr;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> FirstKeyText = nullptr;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> SecondKeyButton = nullptr;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> SecondKeyText = nullptr;

	//この行のマッピング名
	FName MappingName;
};