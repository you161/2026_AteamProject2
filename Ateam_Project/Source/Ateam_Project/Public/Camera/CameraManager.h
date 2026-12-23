
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CameraManager.generated.h"

class UPlayerData;
class UInputManager;

/**
 * カメラ管理クラス
 */
UCLASS()
class ATEAM_PROJECT_API ACameraManager : public AActor
{
	GENERATED_BODY()
	
public:	
	ACameraManager();

protected:
	virtual void BeginPlay() override;

	//InputManagerを初期化する関数
	void InitializeInputManager();

public:	
	virtual void Tick(float DeltaTime) override;
	//カメラのズーム処理を行う関数
	void ZoomCamera();
	//カメラの座標を更新する関数
	void UpdateLocation();

protected:
	//カメラを制御するアクター
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<AActor> CameraActor = nullptr;
	//プレイヤー
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<AActor> PlayerActor = nullptr;
	//カメラのズーム速度
	UPROPERTY(EditAnywhere, Category = "Camera|Zoom")
	float ZoomSpeed = 500.0f;
	//カメラの最小距離
	UPROPERTY(EditAnywhere, Category = "Camera|Zoom")
	float MinDistance = 200.0f;
	//カメラの最大距離
	UPROPERTY(EditAnywhere, Category = "Camera|Zoom")
	float MaxDistance = 1500.0f;
	//カメラの最小座標
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera|Move")
	FVector MinLocation = FVector(0, 0, 0);
	//カメラの最大座標
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera|Move")
	FVector MaxLocation = FVector(0, 0, 0);

private:
	//入力管理を行うオブジェクト
	UPROPERTY(Transient)
	TObjectPtr<UInputManager> InputManager = nullptr;
	FVector LastPlayerLocation = FVector(0, 0, 0);
};