#pragma once

#include "CoreMinimal.h"

/**
 * 指定タグのアクターから、範囲内の最初の1体をロックオンする。
 */
class FThrowableLockOn
{
public:
	//ロックオン対象を更新する
	void Update(const UObject* WorldContext, const FVector& Origin, float Range, FName Tag);
	//現在の対象を返す(いなければnullptr)
	AActor* GetTarget() const { return Target.Get(); }
	bool HasTarget() const { return Target.IsValid(); }
	void Reset() { Target.Reset(); }

private:
	TWeakObjectPtr<AActor> Target;
};