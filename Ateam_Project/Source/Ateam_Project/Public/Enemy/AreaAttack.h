#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AreaAttack.generated.h"

class UStaticMesh;
class UStaticMeshComponent;
class UMaterialInterface;
class AEnemyManager;

UENUM(BlueprintType)
enum class EAreaAttackPattern : uint8
{
	Quadrant = 0,//2x2
	Row = 1,	 //1x4
	Column = 2	 //4x1
};

//攻撃の進行状態
enum class EAreaAttackPhase : uint8
{
	Idle,
	Warning,
	Attack
};

USTRUCT(BlueprintType)
struct FAreaAttackLocationList
{
	GENERATED_BODY()

public:
	//攻撃場所のアクター(地面上の中心に置く)
	UPROPERTY(EditAnywhere, Category = "Attack")
	TArray<TObjectPtr<AActor>> Locations = {};
};

USTRUCT(BlueprintType)
struct FAreaAttackData
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category = "Attack", meta = (DisplayName = "攻撃パターン"))
	EAreaAttackPattern AttackPattern = EAreaAttackPattern::Quadrant;

	UPROPERTY(EditAnywhere, Category = "Attack", meta = (DisplayName = "何番目の場所を攻撃するか(0～3)"))
	int32 AttackLocationIndex = 0;

	UPROPERTY(EditAnywhere, Category = "Attack", meta = (DisplayName = "予兆時間"))
	float WarningTime = 2.0f;

	UPROPERTY(EditAnywhere, Category = "Attack", meta = (DisplayName = "攻撃時間"))
	float AttackTime = 1.0f;
};

UCLASS()
class ATEAM_PROJECT_API AAreaAttack : public AActor
{
	GENERATED_BODY()

public:
	AAreaAttack();

	virtual void Tick(float DeltaTime) override;

	//パラメータを設定して予兆を開始する
	void SetParameters(
		const FAreaAttackData& InAreaAttackData,
		const TArray<FAreaAttackLocationList>& InAttackLocations,
		const TArray<FVector>& InAttackLocationSizes
	);

protected:
	virtual void BeginPlay() override;

private:
	//パターンと場所番号から攻撃場所のアクターを取得する
	const AActor* GetTargetActor() const;
	//パターンに対応するサイズを取得する
	FVector GetAttackSize() const;
	//予兆のPlaneを出す
	void StartWarning();
	//予兆のPlaneを進行度に合わせて広げる
	void UpdateWarning();
	//予兆を消して攻撃のCubeを出す
	void StartAttack();
	//Cubeに重なっているプレイヤーを調べる
	void CheckHit();
	//メッシュを1つ生成する
	UStaticMeshComponent* CreateMesh(UStaticMesh* Mesh, UMaterialInterface* Material, const FVector& Location);

private:
	//攻撃場所の配列(要素0:四分割、1:横一列、2:縦一列)
	UPROPERTY(EditAnywhere, Category = "Attack", meta = (AllowPrivateAccess = "true"))
	TArray<FAreaAttackLocationList> AttackLocations = {};

	//パターンごとのサイズ(幅、奥行き、高さ)。並びはAttackLocationsと同じ
	UPROPERTY(EditAnywhere, Category = "Attack", meta = (AllowPrivateAccess = "true"))
	TArray<FVector> AttackLocationSizes = {};

	// 攻撃の設定
	UPROPERTY(EditAnywhere, Category = "Attack", meta = (AllowPrivateAccess = "true"))
	FAreaAttackData AreaAttackData = {};

	//予兆のメッシュ(Plane)
	UPROPERTY(EditDefaultsOnly, Category = "Attack|Mesh", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UStaticMesh> WarningMesh = nullptr;

	//予兆のマテリアル
	UPROPERTY(EditDefaultsOnly, Category = "Attack|Mesh", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UMaterialInterface> WarningMaterial = nullptr;

	//攻撃のメッシュ(Cube)
	UPROPERTY(EditDefaultsOnly, Category = "Attack|Mesh", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UStaticMesh> AttackMesh = nullptr;

	//攻撃のマテリアル
	UPROPERTY(EditDefaultsOnly, Category = "Attack|Mesh", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UMaterialInterface> AttackMaterial = nullptr;

	//生成した予兆
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> WarningComponents = {};

	//生成した攻撃
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> AttackComponents = {};

	EAreaAttackPhase Phase = EAreaAttackPhase::Idle;
	float ElapsedTime = 0.0f;
	bool bHasDamaged = false;

	TObjectPtr<AEnemyManager> EnemyManager = nullptr;
};