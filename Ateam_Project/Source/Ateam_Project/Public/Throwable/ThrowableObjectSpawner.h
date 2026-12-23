#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ThrowableObjectSpawner.generated.h"

class AThrowableObject;
class AThrowableManager;
class AEffectManager;

/**
 * 投擲オブジェクトを一定間隔で生成するクラス。
 */
UCLASS()
class ATEAM_PROJECT_API AThrowableObjectSpawner : public AActor
{
	GENERATED_BODY()

public:
	AThrowableObjectSpawner();

	//生成処理
	AThrowableObject* SpawnObject(AActor *Player, AThrowableManager *ThrowableManager);

protected:
	virtual void BeginPlay() override;

protected:
	//生成するクラス
	UPROPERTY(EditAnywhere, Category = "Spawn|SpawnObject")
	TSubclassOf<AThrowableObject> ObjectClass = nullptr;
	//エフェクト管理アクター
	UPROPERTY(EditInstanceOnly, Category = "Spawn|Effect")
	TObjectPtr<AEffectManager> EffectManager = nullptr;
};