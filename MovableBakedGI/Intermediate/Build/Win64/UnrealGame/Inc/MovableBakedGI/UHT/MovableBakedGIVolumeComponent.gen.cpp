// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "MovableBakedGI/Public/MovableBakedGIVolumeComponent.h"
PRAGMA_DISABLE_DEPRECATION_WARNINGS
void EmptyLinkFunctionForGeneratedCodeMovableBakedGIVolumeComponent() {}

// Begin Cross Module References
COREUOBJECT_API UScriptStruct* Z_Construct_UScriptStruct_FLinearColor();
ENGINE_API UClass* Z_Construct_UClass_UMaterialInterface_NoRegister();
ENGINE_API UClass* Z_Construct_UClass_UPrimitiveComponent();
ENGINE_API UClass* Z_Construct_UClass_UTextureRenderTarget2D_NoRegister();
MOVABLEBAKEDGI_API UClass* Z_Construct_UClass_UMBGIDDGIBakeSettings_NoRegister();
MOVABLEBAKEDGI_API UClass* Z_Construct_UClass_UMBGIStaticDDGIAsset_NoRegister();
MOVABLEBAKEDGI_API UClass* Z_Construct_UClass_UMovableBakedGIVolumeComponent();
MOVABLEBAKEDGI_API UClass* Z_Construct_UClass_UMovableBakedGIVolumeComponent_NoRegister();
UPackage* Z_Construct_UPackage__Script_MovableBakedGI();
// End Cross Module References

// Begin Class UMovableBakedGIVolumeComponent Function ApplyAsset
struct Z_Construct_UFunction_UMovableBakedGIVolumeComponent_ApplyAsset_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "CallInEditor", "true" },
		{ "Category", "Static DDGI" },
		{ "ModuleRelativePath", "Public/MovableBakedGIVolumeComponent.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UMovableBakedGIVolumeComponent_ApplyAsset_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_UMovableBakedGIVolumeComponent, nullptr, "ApplyAsset", nullptr, nullptr, nullptr, 0, 0, RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UMovableBakedGIVolumeComponent_ApplyAsset_Statics::Function_MetaDataParams), Z_Construct_UFunction_UMovableBakedGIVolumeComponent_ApplyAsset_Statics::Function_MetaDataParams) };
UFunction* Z_Construct_UFunction_UMovableBakedGIVolumeComponent_ApplyAsset()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UMovableBakedGIVolumeComponent_ApplyAsset_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UMovableBakedGIVolumeComponent::execApplyAsset)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->ApplyAsset();
	P_NATIVE_END;
}
// End Class UMovableBakedGIVolumeComponent Function ApplyAsset

// Begin Class UMovableBakedGIVolumeComponent Function SetBlendAlpha
struct Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetBlendAlpha_Statics
{
	struct MovableBakedGIVolumeComponent_eventSetBlendAlpha_Parms
	{
		float NewBlendAlpha;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "BlueprintSetter", "" },
		{ "Category", "Static DDGI" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// NOTE: the legacy per-actor \"runtime shader\" tweaks (neutral-ambient reject, colour-bleed boost,\n// sky-colour reject, indirect curve LUT, probe-blend sharpness, normal/view bias) were removed. They were\n// tuned for the deprecated bake and distorted the GI; the runtime now shows the baked GI undistorted.\n" },
#endif
		{ "ModuleRelativePath", "Public/MovableBakedGIVolumeComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "NOTE: the legacy per-actor \"runtime shader\" tweaks (neutral-ambient reject, colour-bleed boost,\nsky-colour reject, indirect curve LUT, probe-blend sharpness, normal/view bias) were removed. They were\ntuned for the deprecated bake and distorted the GI; the runtime now shows the baked GI undistorted." },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_NewBlendAlpha;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetBlendAlpha_Statics::NewProp_NewBlendAlpha = { "NewBlendAlpha", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(MovableBakedGIVolumeComponent_eventSetBlendAlpha_Parms, NewBlendAlpha), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetBlendAlpha_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetBlendAlpha_Statics::NewProp_NewBlendAlpha,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetBlendAlpha_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetBlendAlpha_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_UMovableBakedGIVolumeComponent, nullptr, "SetBlendAlpha", nullptr, nullptr, Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetBlendAlpha_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetBlendAlpha_Statics::PropPointers), sizeof(Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetBlendAlpha_Statics::MovableBakedGIVolumeComponent_eventSetBlendAlpha_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetBlendAlpha_Statics::Function_MetaDataParams), Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetBlendAlpha_Statics::Function_MetaDataParams) };
static_assert(sizeof(Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetBlendAlpha_Statics::MovableBakedGIVolumeComponent_eventSetBlendAlpha_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetBlendAlpha()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetBlendAlpha_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UMovableBakedGIVolumeComponent::execSetBlendAlpha)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_NewBlendAlpha);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->SetBlendAlpha(Z_Param_NewBlendAlpha);
	P_NATIVE_END;
}
// End Class UMovableBakedGIVolumeComponent Function SetBlendAlpha

// Begin Class UMovableBakedGIVolumeComponent Function SetIntensity
struct Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetIntensity_Statics
{
	struct MovableBakedGIVolumeComponent_eventSetIntensity_Parms
	{
		float NewIntensity;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "BlueprintSetter", "" },
		{ "Category", "Static DDGI" },
		{ "ModuleRelativePath", "Public/MovableBakedGIVolumeComponent.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_NewIntensity;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetIntensity_Statics::NewProp_NewIntensity = { "NewIntensity", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(MovableBakedGIVolumeComponent_eventSetIntensity_Parms, NewIntensity), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetIntensity_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetIntensity_Statics::NewProp_NewIntensity,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetIntensity_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetIntensity_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_UMovableBakedGIVolumeComponent, nullptr, "SetIntensity", nullptr, nullptr, Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetIntensity_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetIntensity_Statics::PropPointers), sizeof(Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetIntensity_Statics::MovableBakedGIVolumeComponent_eventSetIntensity_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetIntensity_Statics::Function_MetaDataParams), Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetIntensity_Statics::Function_MetaDataParams) };
static_assert(sizeof(Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetIntensity_Statics::MovableBakedGIVolumeComponent_eventSetIntensity_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetIntensity()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetIntensity_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UMovableBakedGIVolumeComponent::execSetIntensity)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_NewIntensity);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->SetIntensity(Z_Param_NewIntensity);
	P_NATIVE_END;
}
// End Class UMovableBakedGIVolumeComponent Function SetIntensity

// Begin Class UMovableBakedGIVolumeComponent Function SetStateAIndex
struct Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetStateAIndex_Statics
{
	struct MovableBakedGIVolumeComponent_eventSetStateAIndex_Parms
	{
		int32 NewStateAIndex;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Static DDGI" },
		{ "ModuleRelativePath", "Public/MovableBakedGIVolumeComponent.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FIntPropertyParams NewProp_NewStateAIndex;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FIntPropertyParams Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetStateAIndex_Statics::NewProp_NewStateAIndex = { "NewStateAIndex", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(MovableBakedGIVolumeComponent_eventSetStateAIndex_Parms, NewStateAIndex), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetStateAIndex_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetStateAIndex_Statics::NewProp_NewStateAIndex,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetStateAIndex_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetStateAIndex_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_UMovableBakedGIVolumeComponent, nullptr, "SetStateAIndex", nullptr, nullptr, Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetStateAIndex_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetStateAIndex_Statics::PropPointers), sizeof(Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetStateAIndex_Statics::MovableBakedGIVolumeComponent_eventSetStateAIndex_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetStateAIndex_Statics::Function_MetaDataParams), Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetStateAIndex_Statics::Function_MetaDataParams) };
static_assert(sizeof(Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetStateAIndex_Statics::MovableBakedGIVolumeComponent_eventSetStateAIndex_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetStateAIndex()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetStateAIndex_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UMovableBakedGIVolumeComponent::execSetStateAIndex)
{
	P_GET_PROPERTY(FIntProperty,Z_Param_NewStateAIndex);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->SetStateAIndex(Z_Param_NewStateAIndex);
	P_NATIVE_END;
}
// End Class UMovableBakedGIVolumeComponent Function SetStateAIndex

// Begin Class UMovableBakedGIVolumeComponent Function SetStateBIndex
struct Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetStateBIndex_Statics
{
	struct MovableBakedGIVolumeComponent_eventSetStateBIndex_Parms
	{
		int32 NewStateBIndex;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Static DDGI" },
		{ "ModuleRelativePath", "Public/MovableBakedGIVolumeComponent.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FIntPropertyParams NewProp_NewStateBIndex;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FIntPropertyParams Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetStateBIndex_Statics::NewProp_NewStateBIndex = { "NewStateBIndex", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(MovableBakedGIVolumeComponent_eventSetStateBIndex_Parms, NewStateBIndex), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetStateBIndex_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetStateBIndex_Statics::NewProp_NewStateBIndex,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetStateBIndex_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetStateBIndex_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_UMovableBakedGIVolumeComponent, nullptr, "SetStateBIndex", nullptr, nullptr, Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetStateBIndex_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetStateBIndex_Statics::PropPointers), sizeof(Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetStateBIndex_Statics::MovableBakedGIVolumeComponent_eventSetStateBIndex_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetStateBIndex_Statics::Function_MetaDataParams), Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetStateBIndex_Statics::Function_MetaDataParams) };
static_assert(sizeof(Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetStateBIndex_Statics::MovableBakedGIVolumeComponent_eventSetStateBIndex_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetStateBIndex()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetStateBIndex_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UMovableBakedGIVolumeComponent::execSetStateBIndex)
{
	P_GET_PROPERTY(FIntProperty,Z_Param_NewStateBIndex);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->SetStateBIndex(Z_Param_NewStateBIndex);
	P_NATIVE_END;
}
// End Class UMovableBakedGIVolumeComponent Function SetStateBIndex

// Begin Class UMovableBakedGIVolumeComponent Function ValidateAsset
struct Z_Construct_UFunction_UMovableBakedGIVolumeComponent_ValidateAsset_Statics
{
	struct MovableBakedGIVolumeComponent_eventValidateAsset_Parms
	{
		FText OutMessage;
		bool ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "CallInEditor", "true" },
		{ "Category", "Static DDGI" },
		{ "ModuleRelativePath", "Public/MovableBakedGIVolumeComponent.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FTextPropertyParams NewProp_OutMessage;
	static void NewProp_ReturnValue_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FTextPropertyParams Z_Construct_UFunction_UMovableBakedGIVolumeComponent_ValidateAsset_Statics::NewProp_OutMessage = { "OutMessage", nullptr, (EPropertyFlags)0x0010000000000180, UECodeGen_Private::EPropertyGenFlags::Text, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(MovableBakedGIVolumeComponent_eventValidateAsset_Parms, OutMessage), METADATA_PARAMS(0, nullptr) };
void Z_Construct_UFunction_UMovableBakedGIVolumeComponent_ValidateAsset_Statics::NewProp_ReturnValue_SetBit(void* Obj)
{
	((MovableBakedGIVolumeComponent_eventValidateAsset_Parms*)Obj)->ReturnValue = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UFunction_UMovableBakedGIVolumeComponent_ValidateAsset_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(MovableBakedGIVolumeComponent_eventValidateAsset_Parms), &Z_Construct_UFunction_UMovableBakedGIVolumeComponent_ValidateAsset_Statics::NewProp_ReturnValue_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UMovableBakedGIVolumeComponent_ValidateAsset_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UMovableBakedGIVolumeComponent_ValidateAsset_Statics::NewProp_OutMessage,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UMovableBakedGIVolumeComponent_ValidateAsset_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UMovableBakedGIVolumeComponent_ValidateAsset_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UMovableBakedGIVolumeComponent_ValidateAsset_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_UMovableBakedGIVolumeComponent, nullptr, "ValidateAsset", nullptr, nullptr, Z_Construct_UFunction_UMovableBakedGIVolumeComponent_ValidateAsset_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_UMovableBakedGIVolumeComponent_ValidateAsset_Statics::PropPointers), sizeof(Z_Construct_UFunction_UMovableBakedGIVolumeComponent_ValidateAsset_Statics::MovableBakedGIVolumeComponent_eventValidateAsset_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54420401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UMovableBakedGIVolumeComponent_ValidateAsset_Statics::Function_MetaDataParams), Z_Construct_UFunction_UMovableBakedGIVolumeComponent_ValidateAsset_Statics::Function_MetaDataParams) };
static_assert(sizeof(Z_Construct_UFunction_UMovableBakedGIVolumeComponent_ValidateAsset_Statics::MovableBakedGIVolumeComponent_eventValidateAsset_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UMovableBakedGIVolumeComponent_ValidateAsset()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UMovableBakedGIVolumeComponent_ValidateAsset_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UMovableBakedGIVolumeComponent::execValidateAsset)
{
	P_GET_PROPERTY_REF(FTextProperty,Z_Param_Out_OutMessage);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(bool*)Z_Param__Result=P_THIS->ValidateAsset(Z_Param_Out_OutMessage);
	P_NATIVE_END;
}
// End Class UMovableBakedGIVolumeComponent Function ValidateAsset

// Begin Class UMovableBakedGIVolumeComponent
void UMovableBakedGIVolumeComponent::StaticRegisterNativesUMovableBakedGIVolumeComponent()
{
	UClass* Class = UMovableBakedGIVolumeComponent::StaticClass();
	static const FNameNativePtrPair Funcs[] = {
		{ "ApplyAsset", &UMovableBakedGIVolumeComponent::execApplyAsset },
		{ "SetBlendAlpha", &UMovableBakedGIVolumeComponent::execSetBlendAlpha },
		{ "SetIntensity", &UMovableBakedGIVolumeComponent::execSetIntensity },
		{ "SetStateAIndex", &UMovableBakedGIVolumeComponent::execSetStateAIndex },
		{ "SetStateBIndex", &UMovableBakedGIVolumeComponent::execSetStateBIndex },
		{ "ValidateAsset", &UMovableBakedGIVolumeComponent::execValidateAsset },
	};
	FNativeFunctionRegistrar::RegisterFunctions(Class, Funcs, UE_ARRAY_COUNT(Funcs));
}
IMPLEMENT_CLASS_NO_AUTO_REGISTRATION(UMovableBakedGIVolumeComponent);
UClass* Z_Construct_UClass_UMovableBakedGIVolumeComponent_NoRegister()
{
	return UMovableBakedGIVolumeComponent::StaticClass();
}
struct Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
		{ "BlueprintSpawnableComponent", "" },
		{ "ClassGroupNames", "Rendering" },
		{ "HideCategories", "Mobility VirtualTexture Trigger" },
		{ "IncludePath", "MovableBakedGIVolumeComponent.h" },
		{ "ModuleRelativePath", "Public/MovableBakedGIVolumeComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DDGIAsset_MetaData[] = {
		{ "Category", "Static DDGI" },
		{ "ModuleRelativePath", "Public/MovableBakedGIVolumeComponent.h" },
	};
#if WITH_EDITORONLY_DATA
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BakeSettings_MetaData[] = {
		{ "Category", "Static DDGI|Bake" },
		{ "DisplayName", "Bake Settings" },
		{ "ModuleRelativePath", "Public/MovableBakedGIVolumeComponent.h" },
	};
#endif // WITH_EDITORONLY_DATA
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_StateAIndex_MetaData[] = {
		{ "Category", "Static DDGI" },
		{ "ClampMax", "256" },
		{ "ClampMin", "0" },
		{ "ModuleRelativePath", "Public/MovableBakedGIVolumeComponent.h" },
		{ "UIMax", "16" },
		{ "UIMin", "0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_StateBIndex_MetaData[] = {
		{ "Category", "Static DDGI" },
		{ "ClampMax", "256" },
		{ "ClampMin", "0" },
		{ "ModuleRelativePath", "Public/MovableBakedGIVolumeComponent.h" },
		{ "UIMax", "16" },
		{ "UIMin", "0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BlendAlpha_MetaData[] = {
		{ "BlueprintSetter", "SetBlendAlpha" },
		{ "Category", "Static DDGI|Runtime Shader" },
		{ "ClampMax", "1.0" },
		{ "ClampMin", "0.0" },
		{ "DisplayName", "Blend Alpha" },
		{ "ModuleRelativePath", "Public/MovableBakedGIVolumeComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Intensity_MetaData[] = {
		{ "BlueprintSetter", "SetIntensity" },
		{ "Category", "Static DDGI|Runtime Shader" },
		{ "ClampMin", "0.0" },
		{ "DisplayName", "Intensity" },
		{ "ModuleRelativePath", "Public/MovableBakedGIVolumeComponent.h" },
		{ "UIMax", "5.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Priority_MetaData[] = {
		{ "Category", "Static DDGI" },
		{ "ModuleRelativePath", "Public/MovableBakedGIVolumeComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bUseSkyMaterial_MetaData[] = {
		{ "Category", "Static DDGI|Sky" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Drive the sky from a material (blend HDRIs, gradients, day/night, etc.) instead of a flat colour. The\n     *  material is rendered once to an equirectangular environment texture that the bake (missed rays) and the\n     *  runtime fill sample; a material can't be evaluated per-ray directly, so changing it needs a re-bake. */" },
#endif
		{ "DisplayName", "Use Sky Material" },
		{ "ModuleRelativePath", "Public/MovableBakedGIVolumeComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Drive the sky from a material (blend HDRIs, gradients, day/night, etc.) instead of a flat colour. The\nmaterial is rendered once to an equirectangular environment texture that the bake (missed rays) and the\nruntime fill sample; a material can't be evaluated per-ray directly, so changing it needs a re-bake." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_SkyMaterial_MetaData[] = {
		{ "Category", "Static DDGI|Sky" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Equirectangular sky material (UV = lat/long). For an equirect HDRI just sample it by UV and blend. */" },
#endif
		{ "DisplayName", "Sky Material" },
		{ "EditCondition", "bUseSkyMaterial" },
		{ "ModuleRelativePath", "Public/MovableBakedGIVolumeComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Equirectangular sky material (UV = lat/long). For an equirect HDRI just sample it by UV and blend." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_SkyColor_MetaData[] = {
		{ "Category", "Static DDGI|Sky" },
		{ "DisplayName", "Sky Colour" },
		{ "EditCondition", "!bUseSkyMaterial" },
		{ "ModuleRelativePath", "Public/MovableBakedGIVolumeComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_SkyLightIntensityScale_MetaData[] = {
		{ "Category", "Static DDGI|Sky" },
		{ "ClampMin", "0.0" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Brightness of the plugin's sky fill (0 = off). Applied everywhere; reduced inside the box by Exclude From Bounding Box. */" },
#endif
		{ "DisplayName", "Skylight Intensity Scale" },
		{ "ModuleRelativePath", "Public/MovableBakedGIVolumeComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Brightness of the plugin's sky fill (0 = off). Applied everywhere; reduced inside the box by Exclude From Bounding Box." },
#endif
		{ "UIMax", "4.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ExcludeFromBoundingBox_MetaData[] = {
		{ "Category", "Static DDGI|Sky" },
		{ "ClampMax", "1.0" },
		{ "ClampMin", "0.0" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** How much the sky fill is faded out inside this volume. 1 = interior lit by GI only (no fill); 0 = fill applies inside too. */" },
#endif
		{ "DisplayName", "Exclude From Bounding Box" },
		{ "ModuleRelativePath", "Public/MovableBakedGIVolumeComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "How much the sky fill is faded out inside this volume. 1 = interior lit by GI only (no fill); 0 = fill applies inside too." },
#endif
		{ "UIMax", "1.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_SkyRuntimeRT_MetaData[] = {
		{ "ModuleRelativePath", "Public/MovableBakedGIVolumeComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_LastRenderedSkyMaterial_MetaData[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Which material SkyRuntimeRT was last rendered from, so the (expensive) DrawMaterialToRenderTarget only\n// runs when the sky material actually changes - not on every render-state push (e.g. box-handle drags).\n" },
#endif
		{ "ModuleRelativePath", "Public/MovableBakedGIVolumeComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Which material SkyRuntimeRT was last rendered from, so the (expensive) DrawMaterialToRenderTarget only\nruns when the sky material actually changes - not on every render-state push (e.g. box-handle drags)." },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FObjectPropertyParams NewProp_DDGIAsset;
#if WITH_EDITORONLY_DATA
	static const UECodeGen_Private::FObjectPropertyParams NewProp_BakeSettings;
#endif // WITH_EDITORONLY_DATA
	static const UECodeGen_Private::FIntPropertyParams NewProp_StateAIndex;
	static const UECodeGen_Private::FIntPropertyParams NewProp_StateBIndex;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_BlendAlpha;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Intensity;
	static const UECodeGen_Private::FIntPropertyParams NewProp_Priority;
	static void NewProp_bUseSkyMaterial_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bUseSkyMaterial;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_SkyMaterial;
	static const UECodeGen_Private::FStructPropertyParams NewProp_SkyColor;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_SkyLightIntensityScale;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ExcludeFromBoundingBox;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_SkyRuntimeRT;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_LastRenderedSkyMaterial;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static UObject* (*const DependentSingletons[])();
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_UMovableBakedGIVolumeComponent_ApplyAsset, "ApplyAsset" }, // 2066655843
		{ &Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetBlendAlpha, "SetBlendAlpha" }, // 3480405378
		{ &Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetIntensity, "SetIntensity" }, // 1123366603
		{ &Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetStateAIndex, "SetStateAIndex" }, // 2054391176
		{ &Z_Construct_UFunction_UMovableBakedGIVolumeComponent_SetStateBIndex, "SetStateBIndex" }, // 1437155322
		{ &Z_Construct_UFunction_UMovableBakedGIVolumeComponent_ValidateAsset, "ValidateAsset" }, // 2831921184
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<UMovableBakedGIVolumeComponent>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
};
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::NewProp_DDGIAsset = { "DDGIAsset", nullptr, (EPropertyFlags)0x0114000000000005, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMovableBakedGIVolumeComponent, DDGIAsset), Z_Construct_UClass_UMBGIStaticDDGIAsset_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DDGIAsset_MetaData), NewProp_DDGIAsset_MetaData) };
#if WITH_EDITORONLY_DATA
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::NewProp_BakeSettings = { "BakeSettings", nullptr, (EPropertyFlags)0x0114000800000001, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMovableBakedGIVolumeComponent, BakeSettings), Z_Construct_UClass_UMBGIDDGIBakeSettings_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BakeSettings_MetaData), NewProp_BakeSettings_MetaData) };
#endif // WITH_EDITORONLY_DATA
const UECodeGen_Private::FIntPropertyParams Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::NewProp_StateAIndex = { "StateAIndex", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMovableBakedGIVolumeComponent, StateAIndex), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_StateAIndex_MetaData), NewProp_StateAIndex_MetaData) };
const UECodeGen_Private::FIntPropertyParams Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::NewProp_StateBIndex = { "StateBIndex", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMovableBakedGIVolumeComponent, StateBIndex), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_StateBIndex_MetaData), NewProp_StateBIndex_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::NewProp_BlendAlpha = { "BlendAlpha", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMovableBakedGIVolumeComponent, BlendAlpha), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BlendAlpha_MetaData), NewProp_BlendAlpha_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::NewProp_Intensity = { "Intensity", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMovableBakedGIVolumeComponent, Intensity), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Intensity_MetaData), NewProp_Intensity_MetaData) };
const UECodeGen_Private::FIntPropertyParams Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::NewProp_Priority = { "Priority", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMovableBakedGIVolumeComponent, Priority), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Priority_MetaData), NewProp_Priority_MetaData) };
void Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::NewProp_bUseSkyMaterial_SetBit(void* Obj)
{
	((UMovableBakedGIVolumeComponent*)Obj)->bUseSkyMaterial = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::NewProp_bUseSkyMaterial = { "bUseSkyMaterial", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(UMovableBakedGIVolumeComponent), &Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::NewProp_bUseSkyMaterial_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bUseSkyMaterial_MetaData), NewProp_bUseSkyMaterial_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::NewProp_SkyMaterial = { "SkyMaterial", nullptr, (EPropertyFlags)0x0114000000000005, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMovableBakedGIVolumeComponent, SkyMaterial), Z_Construct_UClass_UMaterialInterface_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_SkyMaterial_MetaData), NewProp_SkyMaterial_MetaData) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::NewProp_SkyColor = { "SkyColor", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMovableBakedGIVolumeComponent, SkyColor), Z_Construct_UScriptStruct_FLinearColor, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_SkyColor_MetaData), NewProp_SkyColor_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::NewProp_SkyLightIntensityScale = { "SkyLightIntensityScale", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMovableBakedGIVolumeComponent, SkyLightIntensityScale), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_SkyLightIntensityScale_MetaData), NewProp_SkyLightIntensityScale_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::NewProp_ExcludeFromBoundingBox = { "ExcludeFromBoundingBox", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMovableBakedGIVolumeComponent, ExcludeFromBoundingBox), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ExcludeFromBoundingBox_MetaData), NewProp_ExcludeFromBoundingBox_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::NewProp_SkyRuntimeRT = { "SkyRuntimeRT", nullptr, (EPropertyFlags)0x0144000000002000, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMovableBakedGIVolumeComponent, SkyRuntimeRT), Z_Construct_UClass_UTextureRenderTarget2D_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_SkyRuntimeRT_MetaData), NewProp_SkyRuntimeRT_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::NewProp_LastRenderedSkyMaterial = { "LastRenderedSkyMaterial", nullptr, (EPropertyFlags)0x0144000000002000, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMovableBakedGIVolumeComponent, LastRenderedSkyMaterial), Z_Construct_UClass_UMaterialInterface_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_LastRenderedSkyMaterial_MetaData), NewProp_LastRenderedSkyMaterial_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::NewProp_DDGIAsset,
#if WITH_EDITORONLY_DATA
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::NewProp_BakeSettings,
#endif // WITH_EDITORONLY_DATA
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::NewProp_StateAIndex,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::NewProp_StateBIndex,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::NewProp_BlendAlpha,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::NewProp_Intensity,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::NewProp_Priority,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::NewProp_bUseSkyMaterial,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::NewProp_SkyMaterial,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::NewProp_SkyColor,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::NewProp_SkyLightIntensityScale,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::NewProp_ExcludeFromBoundingBox,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::NewProp_SkyRuntimeRT,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::NewProp_LastRenderedSkyMaterial,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::PropPointers) < 2048);
UObject* (*const Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_UPrimitiveComponent,
	(UObject* (*)())Z_Construct_UPackage__Script_MovableBakedGI,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::ClassParams = {
	&UMovableBakedGIVolumeComponent::StaticClass,
	"Engine",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	FuncInfo,
	Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	UE_ARRAY_COUNT(FuncInfo),
	UE_ARRAY_COUNT(Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::PropPointers),
	0,
	0x00B000A4u,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::Class_MetaDataParams), Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::Class_MetaDataParams)
};
UClass* Z_Construct_UClass_UMovableBakedGIVolumeComponent()
{
	if (!Z_Registration_Info_UClass_UMovableBakedGIVolumeComponent.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_UMovableBakedGIVolumeComponent.OuterSingleton, Z_Construct_UClass_UMovableBakedGIVolumeComponent_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_UMovableBakedGIVolumeComponent.OuterSingleton;
}
template<> MOVABLEBAKEDGI_API UClass* StaticClass<UMovableBakedGIVolumeComponent>()
{
	return UMovableBakedGIVolumeComponent::StaticClass();
}
DEFINE_VTABLE_PTR_HELPER_CTOR(UMovableBakedGIVolumeComponent);
UMovableBakedGIVolumeComponent::~UMovableBakedGIVolumeComponent() {}
// End Class UMovableBakedGIVolumeComponent

// Begin Registration
struct Z_CompiledInDeferFile_FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MovableBakedGIVolumeComponent_h_Statics
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_UMovableBakedGIVolumeComponent, UMovableBakedGIVolumeComponent::StaticClass, TEXT("UMovableBakedGIVolumeComponent"), &Z_Registration_Info_UClass_UMovableBakedGIVolumeComponent, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(UMovableBakedGIVolumeComponent), 3340082655U) },
	};
};
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MovableBakedGIVolumeComponent_h_1589120377(TEXT("/Script/MovableBakedGI"),
	Z_CompiledInDeferFile_FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MovableBakedGIVolumeComponent_h_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MovableBakedGIVolumeComponent_h_Statics::ClassInfo),
	nullptr, 0,
	nullptr, 0);
// End Registration
PRAGMA_ENABLE_DEPRECATION_WARNINGS
