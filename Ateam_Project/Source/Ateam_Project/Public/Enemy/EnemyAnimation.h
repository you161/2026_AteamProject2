// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "EnemyAnimation.generated.h"

class AEnemyActor;
class UAnimMontage;

/**
 *   敵のアニメーション
 */
UCLASS()
class ATEAM_PROJECT_API UEnemyAnimation : public UAnimInstance
{
	GENERATED_BODY()
	
public:
	UEnemyAnimation();

protected:
	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;
	virtual void NativeUninitializeAnimation() override;

private:
	// 被弾の通知を受けて再生する
	void HandleDamaged();

private:
	// ダメージを受けた時のアニメーションモンタージュ
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Components|EnemyAnimation", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UAnimMontage> DamagedMontage = nullptr;

private:
	// EnemyActor
	UPROPERTY(Transient)
	TObjectPtr<AEnemyActor> EnemyActor = nullptr;
	// スケルトンメッシュ
	UPROPERTY(Transient)
	TObjectPtr<USkeletalMeshComponent> MeshComponent = nullptr;
};
