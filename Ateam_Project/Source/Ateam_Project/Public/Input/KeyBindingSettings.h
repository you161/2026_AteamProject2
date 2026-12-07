#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "KeyBindingSettings.generated.h"

class UInputMappingContext;

/**
 * キー割り当て変更の対象にするIMCを登録する設定
 */
UCLASS(Config = Game, DefaultConfig, meta = (DisplayName = "Key Binding"))
class ATEAM_PROJECT_API UKeyBindingSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	UKeyBindingSettings();

	//変更対象のIMC一覧を取得する
	const TArray<TSoftObjectPtr<UInputMappingContext>>& GetRebindableContexts() const { return RebindableContexts; }

private:
	//変更対象のIMC
	UPROPERTY(Config, EditAnywhere, Category = "Key Binding")
	TArray<TSoftObjectPtr<UInputMappingContext>> RebindableContexts;
};