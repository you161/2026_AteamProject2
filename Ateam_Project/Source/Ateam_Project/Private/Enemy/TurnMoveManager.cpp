// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/TurnMoveManager.h"

ATurnMoveManager::ATurnMoveManager()
{
	PrimaryActorTick.bCanEverTick = true;

}

void ATurnMoveManager::BeginPlay()
{
	Super::BeginPlay();
	

}

void ATurnMoveManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ATurnMoveManager::SetInitalize(int32 Count, float Delay)
{
	SpawnCount = Count;
	InitialDelay = Delay;
}