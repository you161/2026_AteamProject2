#include "UI/ResultWidget.h"
#include "Components/TextBlock.h"
#include "Engine/GameInstance.h"
#include "Time/TimeRecordSubsystem.h"

void UResultWidget::NativeConstruct()
{
    Super::NativeConstruct();

    UE_LOG(LogTemp, Warning, TEXT("ResultWidget NativeConstruct / World: %s"),
        *GetWorld()->GetName());

    UGameInstance* GameInstance = GetGameInstance();
    if (!GameInstance) return;

    const UTimeRecordSubsystem* TimeRecord = GameInstance->GetSubsystem<UTimeRecordSubsystem>();
    if (!TimeRecord) return;

    // 「分:秒.1/100秒」の形にする
    const int32 Total = FMath::FloorToInt32(TimeRecord->GetClearTime() * 100.0);
    const FString Str = FString::Printf(TEXT("%02d:%02d.%02d"),
        Total / 6000, (Total / 100) % 60, Total % 100);

    TimeText->SetText(FText::FromString(Str));
}