#include "Input/KeyBindingSubsystem.h"

#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "GameplayTagContainer.h"
#include "UserSettings/EnhancedInputUserSettings.h"
#include "Input/KeyBindingSettings.h"

void UKeyBindingSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Collection.InitializeDependency<UEnhancedInputLocalPlayerSubsystem>();

	Super::Initialize(Collection);
}

//Enhanced Inputのユーザー設定を取得する
UEnhancedInputUserSettings* UKeyBindingSubsystem::GetUserSettings() const
{
	ULocalPlayer* LocalPlayer = GetLocalPlayer();

	if (!IsValid(LocalPlayer))
	{
		return nullptr;
	}

	UEnhancedInputLocalPlayerSubsystem* InputSubsystem =
		LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();

	if (!IsValid(InputSubsystem))
	{
		return nullptr;
	}

	return InputSubsystem->GetUserSettings();
}

//設定に登録されたIMCをユーザー設定に登録する
void UKeyBindingSubsystem::EnsureContextsRegistered() const
{
	if (bContextsRegistered)
	{
		return;
	}

	UEnhancedInputUserSettings* UserSettings = GetUserSettings();

	if (!IsValid(UserSettings))
	{
		//まだ初期化されていない
		return;
	}

	const UKeyBindingSettings* Settings = GetDefault<UKeyBindingSettings>();

	for (const TSoftObjectPtr<UInputMappingContext>& SoftContext : Settings->GetRebindableContexts())
	{
		UInputMappingContext* Context = SoftContext.LoadSynchronous();

		if (!IsValid(Context))
		{
			UE_LOG(LogTemp, Warning, TEXT("[KeyBinding] A context failed to load."));
			continue;
		}

		UserSettings->RegisterInputMappingContext(Context);
	}

	bContextsRegistered = true;
}

//表示用の割り当て一覧を取得する
TArray<FKeyBindingEntry> UKeyBindingSubsystem::GetBindingEntries() const
{
	EnsureContextsRegistered();

	TArray<FKeyBindingEntry> Entries;

	UEnhancedInputUserSettings* UserSettings = GetUserSettings();

	if (!IsValid(UserSettings))
	{
		UE_LOG(LogTemp, Error, TEXT("[KeyBinding] UserSettings is null."));
		return Entries;
	}

	const UEnhancedPlayerMappableKeyProfile* Profile = UserSettings->GetCurrentKeyProfile();

	if (!IsValid(Profile))
	{
		UE_LOG(LogTemp, Error, TEXT("[KeyBinding] Current key profile is null."));
		return Entries;
	}

	for (const TPair<FName, FKeyMappingRow>& Row : Profile->GetPlayerMappingRows())
	{
		FKeyBindingEntry Entry;
		Entry.MappingName = Row.Key;

		for (const FPlayerKeyMapping& Mapping : Row.Value.Mappings)
		{
			if (Entry.DisplayName.IsEmpty())
			{
				Entry.DisplayName = Mapping.GetDisplayName();
			}

			switch (Mapping.GetSlot())
			{
			case EPlayerMappableKeySlot::First:
				Entry.FirstKey = Mapping.GetCurrentKey();
				break;
			case EPlayerMappableKeySlot::Second:
				Entry.SecondKey = Mapping.GetCurrentKey();
				break;
			default:
				break;
			}
		}

		Entries.Add(Entry);
	}

	//表示順を安定させる
	Entries.Sort([](const FKeyBindingEntry& A, const FKeyBindingEntry& B)
		{
			return A.MappingName.LexicalLess(B.MappingName);
		});

	return Entries;
}

//キーを割り当てる
bool UKeyBindingSubsystem::Rebind(FName MappingName, EKeyBindingSlot Slot, const FKey& NewKey)
{
	EnsureContextsRegistered();

	UEnhancedInputUserSettings* UserSettings = GetUserSettings();

	if (!IsValid(UserSettings) || !NewKey.IsValid())
	{
		return false;
	}

	FMapPlayerKeyArgs Args;
	Args.MappingName = MappingName;
	Args.NewKey = NewKey;
	Args.Slot = (Slot == EKeyBindingSlot::First) ? EPlayerMappableKeySlot::First : EPlayerMappableKeySlot::Second;

	FGameplayTagContainer FailureReason;
	UserSettings->MapPlayerKey(Args, FailureReason);

	if (!FailureReason.IsEmpty())
	{
		UE_LOG(LogTemp, Warning, TEXT("Failed to rebind key: %s"), *FailureReason.ToString());
		return false;
	}

	ApplyAndSave();
	return true;
}

//全ての割り当てを初期状態に戻す
void UKeyBindingSubsystem::ResetToDefault()
{
	EnsureContextsRegistered();

	UEnhancedInputUserSettings* UserSettings = GetUserSettings();

	if (!IsValid(UserSettings))
	{
		return;
	}

	const UEnhancedPlayerMappableKeyProfile* Profile = UserSettings->GetCurrentKeyProfile();

	if (!IsValid(Profile))
	{
		return;
	}

	for (const TPair<FName, FKeyMappingRow>& Row : Profile->GetPlayerMappingRows())
	{
		for (const FPlayerKeyMapping& Mapping : Row.Value.Mappings)
		{
			FMapPlayerKeyArgs Args;
			Args.MappingName = Row.Key;
			Args.Slot = Mapping.GetSlot();
			Args.NewKey = Mapping.GetDefaultKey();

			FGameplayTagContainer FailureReason;
			UserSettings->MapPlayerKey(Args, FailureReason);
		}
	}

	ApplyAndSave();
}

//変更を反映して保存する
void UKeyBindingSubsystem::ApplyAndSave()
{
	UEnhancedInputUserSettings* UserSettings = GetUserSettings();

	if (!IsValid(UserSettings))
	{
		return;
	}

	UserSettings->ApplySettings();
	UserSettings->SaveSettings();

	OnKeyBindingChanged.Broadcast();
}