#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ThrowableObjectData.generated.h"

/**
 * 投げれるオブジェクトのデータを格納するためのデータアセットクラス
 */
UCLASS(BlueprintType)
class UThrowableObjectData : public UDataAsset
{
	GENERATED_BODY()
public:
	//再び爆弾を持てるまでのクールタイム
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Throwable|クールタイム", meta = (ClampMin = "0.0", Units = "s"))
	float PickUpCoolTime = 1.0f;

	//投げられるオブジェクトの移動速度
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Throwable|投擲速度")
	float MoveSpeed = 500.0f;

	//投げた時の上向き角度
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Throwable|放物線")
	float ThrowPitch = 30.0f;

	//重力加速度
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Throwable|放物線")
	float Gravity = 980.0f;

	//持たれてから消えるまでの時間
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Throwable|生存時間")
	float MaxHoldTime = 5.0f;

	//持たれているときのオフセット
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Throwable|オフセット")
	FVector Offset = FVector(100.0f, 0.0f, 50.0f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Throwable|ロックオン")
	FName TargetTag = TEXT("Enemy");

	//ロックオンする範囲
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Throwable|ロックオン", meta = (ClampMin = "0.0"))
	float LockOnRange = 1000.0f;

	//ロックオン時に狙う高さの補正
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Throwable|ロックオン")
	float AimHeightOffset = 0.0f;

	//点滅開始までの時間
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Throwable|点滅", meta = (ClampMin = "0.0"))
	float BlinkStartTime = 2.0f;

	//爆発の判定半径
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Throwable|爆発", meta = (ClampMin = "0.0"))
	float ExplosionRadius = 300.0f;

	//時間切れの爆発でプレイヤーが受けるダメージ
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Throwable|爆発", meta = (ClampMin = "0.0"))
	float ExplosionSelfDamage = 10.0f;
};