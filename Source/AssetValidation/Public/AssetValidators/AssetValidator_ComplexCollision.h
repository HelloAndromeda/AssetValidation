#pragma once

#include "CoreMinimal.h"
#include "AssetValidator.h"
#include "AssetValidator_ComplexCollision.generated.h"

UCLASS()
class UAssetValidator_ComplexCollision: public UAssetValidator
{
	GENERATED_BODY()
	
public:
	UAssetValidator_ComplexCollision();

	//~Begin EditorValidatorBase interface
	virtual bool CanValidateAsset_Implementation(const FAssetData& InAssetData, UObject* InObject, FDataValidationContext& InContext) const override;
protected:
	virtual EDataValidationResult ValidateLoadedAsset_Implementation(const FAssetData& InAssetData, UObject* InAsset, FDataValidationContext& InContext) override;
	//~End EditorValidatorBase interface

	UPROPERTY(Config, EditAnywhere, Category = "Asset Validation")
	bool bValidateMissingComplexCollision = true;

	UPROPERTY(Config, EditAnywhere, Category = "Asset Validation")
	bool bValidateOneSidedCollision = true;
};