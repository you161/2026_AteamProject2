#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PauseMenuComponent.generated.h"

class UPauseMenuWidget;

/**
 * ポーズメニューの開閉を管理するコンポーネント
 */
UCLASS(ClassGroup = (UI), meta = (BlueprintSpawnableComponent))
class ATEAM_PROJECT_API UPauseMenuComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	//ポーズメニューを開く
	void OpenPauseMenu();
	//ポーズメニューを閉じてゲームを再開する
	void ClosePauseMenu();
	//ポーズメニューの開閉を切り替える
	void TogglePauseMenu();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	//ポーズメニューのウィジェットクラス
	UPROPERTY(EditDefaultsOnly, Category = "UI", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<UPauseMenuWidget> PauseMenuClass;

	//ポーズメニューのインスタンス
	UPROPERTY()
	TObjectPtr<UPauseMenuWidget> PauseMenuInstance = nullptr;
};