
#include "GameManager/GameJudge.h"
#include "Health/HitPointBar.h"
#include "Level/LevelManager.h"
#include "Time/TimeRecordSubsystem.h" 
#include "Engine/GameInstance.h"

AGameJudge::AGameJudge()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AGameJudge::BeginPlay()
{
	Super::BeginPlay();

	StartTime = GetWorld()->GetTimeSeconds();

	if(!IsValid(LevelManager))
	{
		UE_LOG(LogTemp, Error, TEXT("LevelManager is null in AGameJudge::BeginPlay"));
	}
}

void AGameJudge::GameClear()const
{
	if (UGameInstance* GameInstance = GetGameInstance())
	{
		if (UTimeRecordSubsystem* TimeRecord = GameInstance->GetSubsystem<UTimeRecordSubsystem>())
		{
			TimeRecord->SetClearTime(GetWorld()->GetTimeSeconds() - StartTime);
		}
	}

	if (IsValid(LevelManager))
	{
		LevelManager->LoadClearLevel();
	}
}

void AGameJudge::GameOver()const
{
	if (IsValid(LevelManager))
	{
		LevelManager->LoadGameOverLevel();
	}
}