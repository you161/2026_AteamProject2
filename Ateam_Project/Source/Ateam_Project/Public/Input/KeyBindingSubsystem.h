#pragma once

#include "CoreMinimal.h"
#include "Subsystems/LocalPlayerSubsystem.h"
#include "Input/KeyBindingTypes.h"
#include "KeyBindingSubsystem.generated.h"

class UEnhancedInputUserSettings;

//割り当てが変更された時に通知するデリゲート
DECLARE_MULTICAST_DELEGATE(FOnKeyBindingChanged);

/**
 * キー割り当ての管理
 */
UCLASS()
class ATEAM_PROJECT_API UKeyBindingSubsystem : public ULocalPlayerSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	//表示用の割り当て一覧を取得する
	TArray<FKeyBindingEntry> GetBindingEntries() const;
	//キーを割り当てる
	bool Rebind(FName MappingName, EKeyBindingSlot Slot, const FKey& NewKey);
	//全ての割り当てを初期状態に戻す
	void ResetToDefault();
	//設定に登録されたIMCをユーザー設定に登録する
	void EnsureContextsRegistered() const;

	//割り当てが変更された時に呼ばれるデリゲート
	FOnKeyBindingChanged OnKeyBindingChanged;

private:
	//Enhanced Inputのユーザー設定を取得する
	UEnhancedInputUserSettings* GetUserSettings() const;
	//変更を反映して保存する
	void ApplyAndSave();
	//IMCを登録済みかどうか
	mutable bool bContextsRegistered = false;
};