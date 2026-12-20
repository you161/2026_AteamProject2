
#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "PlayerData.generated.h"

/**
 * プレイヤーのデータを格納するためのデータアセットクラス
 */
UCLASS(BlueprintType)
class ATEAM_PROJECT_API UPlayerData : public UDataAsset
{
	GENERATED_BODY()
public:
	//プレイヤーの移動速度
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement|移動速度", meta = (ClampMin = "0.0"))
    float MoveSpeed = 00.0f;

	//ダッシュ時の速度倍率
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement|ダッシュ", meta = (ClampMin = "0.0"))
    float DashSpeedRate = 1.5f;

	//プレイヤーの回転速度
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Rotate|回転速度", meta = (ClampMin = "0.0"))
    float RotateSpeed = 500.0f;

	//最大スタミナ
	UPROPERTY(EditAnywhere, Category = "Stamina|最大スタミナ", meta = (ClampMin = "1.0"))
	float MaxStamina = 100.0f;

	//通常移動の入り秒あたりの消費量
	UPROPERTY(EditAnywhere, Category = "Stamina|通常移動の消費量", meta = (ClampMin = "0.0"))
	float StaminaDrainRateNormal = 5.0f;

	//ダッシュ中の1秒あたりの消費量
	UPROPERTY(EditAnywhere, Category = "Stamina|ダッシュの消費量", meta = (ClampMin = "0.0"))
	float StaminaDrainRate = 20.0f;

	//1秒あたりの回復量
	UPROPERTY(EditAnywhere, Category = "Stamina|回復量", meta = (ClampMin = "0.0"))
	float StaminaRecoverRate = 15.0f;

	//ダッシュをやめてから回復が始まるまでの待ち時間
	UPROPERTY(EditAnywhere, Category = "Stamina|自然回復までの待ち時間", meta = (ClampMin = "0.0"))
	float RecoverDelay = 1.0f;

	//枯渇後、再びダッシュできるようになる回復割合
	UPROPERTY(EditAnywhere, Category = "Stamina|ダッシュ可能割合", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float ResumeSprintRatio = 0.2f;

	//アイテム取得時の回復量
	UPROPERTY(EditAnywhere, Category = "Stamina|アイテムの回復量", meta = (ClampMin = "0.0"))
	float ItemRecoverAmount = 20.0f;

    //マウスの感度
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera")
    float MouseSensitivity = 0.1f;

    //コントローラーの感度(度/秒)
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera")
    float GamepadSensitivity = 120.0f;

	//カメラの距離
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera|距離")
    float CameraDistance = 400.0f;

	//カメラの高さオフセット
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera|高さ")
    float CameraHeightOffset = 50.0f;

	//カメラの最小ピッチ角度
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera|最低ピッチ")
    float MinPitch = -60.0f;

	//カメラの最大ピッチ角度
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera|最大ピッチ")
    float MaxPitch = 20.0f;

    //カメラの最小ヨー角度
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera|最低ヨー")
    float MinYaw = -60.0f;

    //カメラの最大ヨー角度
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera|最大ヨー")
    float MaxYaw = 60.0f;
};