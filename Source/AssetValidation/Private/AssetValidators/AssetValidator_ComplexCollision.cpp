#include "AssetValidators/AssetValidator_ComplexCollision.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "PhysicsEngine/BodySetup.h"

#include "AssetValidationDefines.h"
#include "AssetValidationStatics.h"
#include "BodySetupEnums.h"

#define LOCTEXT_NAMESPACE "AssetValidation"

UAssetValidator_ComplexCollision::UAssetValidator_ComplexCollision()
{
	bIsConfigDisabled = false;

	bCanRunParallelMode = true;
	bRequiresLoadedAsset = true;
	bRequiresTopLevelAsset = false;
	bCanValidateActors = true;
}

bool UAssetValidator_ComplexCollision::CanValidateAsset_Implementation(const FAssetData& InAssetData, UObject* InObject, FDataValidationContext& InContext) const
{
	if (!Super::CanValidateAsset_Implementation(InAssetData, InObject, InContext))
	{
		return false;
	}

	const AActor* Actor = Cast<AActor>(InObject);
	return Actor != nullptr && !Actor->IsTemplate();
}

EDataValidationResult UAssetValidator_ComplexCollision::ValidateLoadedAsset_Implementation(const FAssetData& InAssetData, UObject* InAsset, FDataValidationContext& InContext)
{
	TRACE_CPUPROFILER_EVENT_SCOPE_ON_CHANNEL(UAssetValidator_ComplexCollision, AssetValidationChannel);

	const AActor* Actor = CastChecked<AActor>(InAsset);

	TArray<UStaticMeshComponent*> Components;
	Actor->GetComponents(Components);

	TSet<const UStaticMesh*> ReportedMeshes;
	EDataValidationResult Result = EDataValidationResult::Valid;
	for (const UStaticMeshComponent* Component : Components)
	{
		const UStaticMesh* Mesh = Component->GetStaticMesh();
		if (Mesh == nullptr || !Component->IsQueryCollisionEnabled() || ReportedMeshes.Contains(Mesh))
		{
			continue;
		}

		const UBodySetup* BodySetup = Mesh->GetBodySetup();
		if (BodySetup == nullptr)
		{
			continue;
		}

		const TEnumAsByte<ECollisionTraceFlag> CollisionTraceFlag = BodySetup->GetCollisionTraceFlag();
		if (bValidateMissingComplexCollision && CollisionTraceFlag != CTF_UseSimpleAsComplex && !Mesh->ContainsPhysicsTriMeshData(BodySetup->bMeshCollideAll))
		{
			ReportedMeshes.Add(Mesh);
			UE::AssetValidation::AddTokenMessage(InContext, EMessageSeverity::Error, InAssetData, FString::Printf(TEXT(" (%s): "), *Component->GetName()), FAssetData{Mesh}, FString{" "},
				LOCTEXT("ComplexCollision_Missing", "has no complex collision, so complex traces pass through it: enable collision on its LOD sections or set Collision Complexity to Use Simple Collision As Complex.")
			);
			Result &= EDataValidationResult::Invalid;
			continue;
		}

		if (bValidateOneSidedCollision && CollisionTraceFlag == CTF_UseComplexAsSimple && !BodySetup->bDoubleSidedGeometry)
		{
			ReportedMeshes.Add(Mesh);
			UE::AssetValidation::AddTokenMessage(InContext, EMessageSeverity::Error, InAssetData, FString::Printf(TEXT(" (%s): "), *Component->GetName()), FAssetData{Mesh}, FString{" "},
				LOCTEXT("ComplexCollision_OneSided", "uses complex collision as simple, which is passable from the back side: enable Double Sided Geometry in the mesh's Collision settings.")
			);
			Result &= EDataValidationResult::Invalid;
		}
	}

	if (Result != EDataValidationResult::Invalid)
	{
		AssetPasses(InAsset);
	}

	return Result;
}

#undef LOCTEXT_NAMESPACE