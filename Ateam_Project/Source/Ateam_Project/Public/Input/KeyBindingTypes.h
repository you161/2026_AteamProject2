#pragma once

#include "CoreMinimal.h"
#include "InputCoreTypes.h"

//割り当てのスロット
enum class EKeyBindingSlot : uint8
{
	First,
	Second,
};

//オプション画面に表示する1アクション分の割り当て情報
struct FKeyBindingEntry
{
	//内部で使うマッピング名
	FName MappingName;
	//画面に表示する名前
	FText DisplayName;
	//1つ目のスロットのキー
	FKey FirstKey;
	//2つ目のスロットのキー
	FKey SecondKey;
};