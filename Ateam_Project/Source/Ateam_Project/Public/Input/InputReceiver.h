#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "InputActionValue.h"
#include "InputReceiver.generated.h"

class UInputAction;
class UInputMappingContext;
class UInputManager;

/**
 * 入力を受け取るプレイヤーコントローラー
 */
UCLASS()
class ATEAM_PROJECT_API AInputReceiver : public APlayerController
{
	GENERATED_BODY()

public:
	AInputReceiver();

	//InputManagerを取得する
	UInputManager* GetInputManager();

protected:
	virtual void BeginPlay() override;

	virtual void SetupInputComponent() override;
private:
	//移動入力を設定する関数
	void Move(const FInputActionValue& Value);
	//マウス操作の値を設定する関数
	void LookMouse(const FInputActionValue& Value);
	//コントローラーの視点操作の値を設定する関数
	void LookGamepad(const FInputActionValue& Value);
	//インタラクトアクションを設定する関数
	void Interact();
	//ダッシュアクションを設定する関数
	void Dash();
	//ダッシュアクションが終了したときに呼ばれる関数
	void StopDash();
	//ポーズ入力を受け取る関数
	void Pause();
	//カメラのズーム入力を受け取る関数
	void CameraZoom(const FInputActionValue& Value);

private:
	//入力マッピングコンテキスト
	UPROPERTY(EditDefaultsOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputMappingContext> InputMappingContext = nullptr;

	//移動入力
	UPROPERTY(EditDefaultsOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> MoveAction = nullptr;

	//マウス入力
	UPROPERTY(EditDefaultsOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> LookMouseAction = nullptr;

	//コントローラー視点入力
	UPROPERTY(EditDefaultsOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> LookGamepadAction = nullptr;

	//インタラクション入力
	UPROPERTY(EditDefaultsOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> InteractAction = nullptr;

	//ダッシュ入力
	UPROPERTY(EditDefaultsOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> DashAction = nullptr;

	//ポーズ入力
	UPROPERTY(EditDefaultsOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> PauseAction = nullptr;

	//カメラのズーム入力
	UPROPERTY(EditDefaultsOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> CameraZoomAction = nullptr;

	//入力管理を行うオブジェクト
	TObjectPtr<UInputManager> InputManager = nullptr;
};