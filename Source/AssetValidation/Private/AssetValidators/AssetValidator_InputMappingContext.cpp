#include "AssetValidators/AssetValidator_InputMappingContext.h"

#include "AssetValidationDefines.h"
#include "AssetValidationStatics.h"
#include "InputMappingContext.h"

#define LOCTEXT_NAMESPACE "AssetValidation"

UAssetValidator_InputMappingContext::UAssetValidator_InputMappingContext()
{
	bIsConfigDisabled = false;

	bCanRunParallelMode = true;
	bRequiresLoadedAsset = true;
	bRequiresTopLevelAsset = true;
	bCanValidateActors = false;
}

bool UAssetValidator_InputMappingContext::CanValidateAsset_Implementation(const FAssetData& InAssetData, UObject* InObject, FDataValidationContext& InContext) const
{
	return Super::CanValidateAsset_Implementation(InAssetData, InObject, InContext) && InObject != nullptr && InObject->IsA<UInputMappingContext>();
}

EDataValidationResult UAssetValidator_InputMappingContext::ValidateLoadedAsset_Implementation(const FAssetData& InAssetData, UObject* InAsset, FDataValidationContext& InContext)
{
	TRACE_CPUPROFILER_EVENT_SCOPE_ON_CHANNEL(UAssetValidator_InputMappingContext, AssetValidationChannel);

	const UInputMappingContext* Context = CastChecked<UInputMappingContext>(InAsset);

	EDataValidationResult Result = EDataValidationResult::Valid;

	TMap<const UInputAction*, bool> ActionsMappedAsButtons;
	for (const FEnhancedActionKeyMapping& Mapping : Context->GetMappings())
	{
		const UInputAction* Action = Mapping.Action;
		if (Action == nullptr || Action->ValueType == EInputActionValueType::Boolean)
		{
			continue;
		}

		const bool bMappedAsButton = Mapping.Key.IsDigital() && Mapping.Modifiers.IsEmpty() && Action->Modifiers.IsEmpty();
		if (bRequireExplicitButtonModifiers)
		{
			if (bMappedAsButton)
			{
				UE::AssetValidation::AddTokenMessage(InContext, EMessageSeverity::Error, InAssetData,
					FString::Printf(TEXT("maps button %s without modifiers to"), *Mapping.Key.ToString()), FAssetData{Action},
					LOCTEXT("InputMappingContext_ImplicitButtonValue", "which is not Digital (bool): add a modifier that explicitly sets the value (e.g. Scalar), or set its Value Type to Digital (bool).")
				);
				Result &= EDataValidationResult::Invalid;
			}
			continue;
		}

		bool& bAllMappedAsButtons = ActionsMappedAsButtons.FindOrAdd(Action, true);
		bAllMappedAsButtons &= bMappedAsButton;
	}

	for (const TPair<const UInputAction*, bool>& Pair : ActionsMappedAsButtons)
	{
		if (!Pair.Value)
		{
			continue;
		}

		UE::AssetValidation::AddTokenMessage(InContext, EMessageSeverity::Error, InAssetData, FString{"maps only buttons without modifiers to"}, FAssetData{Pair.Key},
			LOCTEXT("InputMappingContext_ButtonAction", "which is not Digital (bool): set its Value Type to Digital (bool).")
		);
		Result &= EDataValidationResult::Invalid;
	}

	if (Result != EDataValidationResult::Invalid)
	{
		AssetPasses(InAsset);
	}

	return Result;
}

#undef LOCTEXT_NAMESPACE