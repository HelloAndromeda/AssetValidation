#pragma once

#include "CoreMinimal.h"
#include "AssetValidator.h"
#include "AssetValidator_InputMappingContext.generated.h"


UCLASS()
class ASSETVALIDATION_API UAssetValidator_InputMappingContext : public UAssetValidator
{
	GENERATED_BODY()
	
public:
	UAssetValidator_InputMappingContext();

	//~Begin EditorValidatorBase interface
	virtual bool CanValidateAsset_Implementation(const FAssetData& InAssetData, UObject* InObject, FDataValidationContext& InContext) const override;
protected:
	virtual EDataValidationResult ValidateLoadedAsset_Implementation(const FAssetData& InAssetData, UObject* InAsset, FDataValidationContext& InContext) override;
	//~End EditorValidatorBase interface

public:
	/**
	 * If enabled, every button (digital key) mapped to a non-bool Input Action must have at least one modifier, either on the mapping or on the action.
	 * Without modifiers a button implicitly produces 1 on the X axis, use a modifier (e.g. Scalar) to set the value explicitly.
	 * If disabled, only reports actions that have all their mappings in the context set to buttons without modifiers.
	 */
	UPROPERTY(Config, EditAnywhere, Category = "Asset Validation")
	bool bRequireExplicitButtonModifiers = true;
};
