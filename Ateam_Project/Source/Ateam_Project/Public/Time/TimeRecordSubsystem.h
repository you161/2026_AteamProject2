#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "TimeRecordSubsystem.generated.h"

UCLASS()
class ATEAM_PROJECT_API UTimeRecordSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable)
    void SetClearTime(double InTime) { ClearTime = InTime; }

    UFUNCTION(BlueprintPure)
    double GetClearTime() const { return ClearTime; }

private:
    double ClearTime = 0.0;
};