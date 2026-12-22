
#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"

#include "Enemy/FallActor.h"
#include "Enemy/FallActorManager.h"
#include "Enemy/TurnMoveActor.h"
#include "Enemy/TurnMoveManager.h"
#include "Enemy/GhostActor.h"
#include "Enemy/GhostActorManager.h"
#include "Enemy/AreaAttack.h"

#include "EnemyData.generated.h"

/**
 *   敵のデータアセットクラス
 */

// 攻撃の種類
UENUM(BlueprintType)
enum class EAttackType : uint8
{
	Fall = 0,
	TurnMove,
	TurnMoveManager UMETA(DisplayName = "TurnMove(複数)"),
	Ghost,
	AreaAttack,
	Reset
};

// 各攻撃のデータ
USTRUCT(BlueprintType)
struct FAttackState
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (DisplayName = "時間"), meta = (ClampMin = "0.0"));
	float AttackTime = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (DisplayName = "攻撃の種類"))
	EAttackType AttackType = EAttackType::Fall;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (DisplayName = "落下攻撃の設定"),
		meta = (EditCondition = "AttackType == EAttackType::Fall", EditConditionHides))
	FFallAttackManagerData FallAttackManagerData = {};

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (DisplayName = "曲線攻撃の設定"),
		meta = (EditCondition = "AttackType == EAttackType::TurnMove", EditConditionHides))
	FTurnMoveAttackData TurnMoveAttackData = {};

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (DisplayName = "曲線攻撃(複数)の設定"),
		meta = (EditCondition = "AttackType == EAttackType::TurnMoveManager", EditConditionHides))
	FTurnMoveManagerData TurnMoveManagerData = {};

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (DisplayName = "突進攻撃の設定"),
		meta = (EditCondition = "AttackType == EAttackType::Ghost", EditConditionHides))
	FGhostAttackManagerData GhostAttackManagerData = {};

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (DisplayName = "エリア攻撃の設定"),
		meta = (EditCondition = "AttackType == EAttackType::AreaAttack", EditConditionHides))
	FAreaAttackData AreaAttackData = {};
};

UCLASS(BlueprintType)
class ATEAM_PROJECT_API UEnemyData : public UDataAsset
{
	GENERATED_BODY()
	
public:
	UEnemyData();
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "攻撃を生成するか")
	bool bIsSpawnAttack = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "攻撃の設定|前半戦", meta = (TitleProperty = "{AttackTime}s - {AttackType}"))
	TArray<FAttackState> FirstHalfAttackStates = {};

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "攻撃の設定|後半戦", meta = (TitleProperty = "{AttackTime}s - {AttackType}"))
	TArray<FAttackState> SecondHalfAttackStates = {};
};
