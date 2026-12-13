#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BombBlinkComponent.generated.h"

class UMaterialInstanceDynamic;

//爆発が近づくほど速く点滅するコンポーネント
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class ATEAM_PROJECT_API UBombBlinkComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UBombBlinkComponent();

	//点滅を開始する(Duration秒かけて加速し、終わったら停止する)
	UFUNCTION(BlueprintCallable, Category = "BombBlink")
	void StartBlink(float Duration);

	//点滅を止めて元の見た目に戻す
	UFUNCTION(BlueprintCallable, Category = "BombBlink")
	void StopBlink();

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	//全ダイナミックマテリアルに値を設定する
	void SetBlinkValue(float Value);

private:
	//開始直後の点滅の速さ
	UPROPERTY(EditAnywhere, Category = "BombBlink", meta = (AllowPrivateAccess = "true", ClampMin = "0.1"))
	float StartSpeed = 2.0f;
	//終了直前の点滅の速さ
	UPROPERTY(EditAnywhere, Category = "BombBlink", meta = (AllowPrivateAccess = "true", ClampMin = "0.1"))
	float EndSpeed = 12.0f;
	//点滅色
	UPROPERTY(EditAnywhere, Category = "BombBlink", meta = (AllowPrivateAccess = "true"))
	FLinearColor BlinkColor = FLinearColor::Red;
	//マテリアル側の点滅強度パラメータ名
	UPROPERTY(EditAnywhere, Category = "BombBlink", meta = (AllowPrivateAccess = "true"))
	FName BlinkParamName = TEXT("DamageFlash");
	//マテリアル側の点滅色パラメータ名
	UPROPERTY(EditAnywhere, Category = "BombBlink", meta = (AllowPrivateAccess = "true"))
	FName BlinkColorParamName = TEXT("FlashColor");

	UPROPERTY()
	TArray<TObjectPtr<UMaterialInstanceDynamic>> DynamicMaterials = {};

	//点滅の総時間
	float TotalDuration = 0.0f;
	//開始からの経過時間
	float Elapsed = 0.0f;
	//積算した波の角度(速さが変わっても波形が飛ばないようにする)
	float Phase = 0.0f;
	bool bIsPlaying = false;
};