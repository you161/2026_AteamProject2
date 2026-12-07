// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/FadeWidget.h"

void UFadeWidget::NativeConstruct()
{
	Super::NativeConstruct();

	BaseColor = GetColorAndOpacity();
	switch (FadeState) {
	case EFadeState::FadeIn: break;
	case EFadeState::FadeOut: BaseColor.A = 0.0f; break;
	}
	SetColorAndOpacity(BaseColor);

	countTime = 0.0f;
}

void UFadeWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	countTime += InDeltaTime;

	float Max = BaseColor.A != 0 ? 0.0f : 1.0f;
	float alpha = FMath::Clamp(countTime / FadeTime, 0.0f, 1.0f);
	FLinearColor newColor = BaseColor;
	newColor.A = FMath::Lerp(BaseColor.A, Max, alpha);
	SetColorAndOpacity(newColor);

	Super::NativeDestruct();
}

void UFadeWidget::NativeDestruct()
{
	
}