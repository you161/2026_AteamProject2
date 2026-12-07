// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "FadeWidget.generated.h"

class UImage;

/**
 *   フェードイン/アウトの管理
 */
UENUM()
enum class EFadeState : uint8
{
	FadeIn = 0,
	FadeOut
};

UCLASS()
class ATEAM_PROJECT_API UFadeWidget : public UUserWidget
{
	GENERATED_BODY()

public:

protected:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	virtual void NativeDestruct() override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings")
	EFadeState FadeState = EFadeState::FadeIn;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings")
	float FadeTime = 0.0f;

private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> FadeImage = nullptr;
	FLinearColor BaseColor = FLinearColor(0.0f, 0.0f, 0.0f, 0.0f);

	float countTime = 0.0f;
};
