// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "MovableBakedGI/Public/MovableBakedGIFunctionLibrary.h"
PRAGMA_DISABLE_DEPRECATION_WARNINGS
void EmptyLinkFunctionForGeneratedCodeMovableBakedGIFunctionLibrary() {}

// Begin Cross Module References
COREUOBJECT_API UClass* Z_Construct_UClass_UObject_NoRegister();
ENGINE_API UClass* Z_Construct_UClass_UBlueprintFunctionLibrary();
MOVABLEBAKEDGI_API UClass* Z_Construct_UClass_UMovableBakedGIFunctionLibrary();
MOVABLEBAKEDGI_API UClass* Z_Construct_UClass_UMovableBakedGIFunctionLibrary_NoRegister();
UPackage* Z_Construct_UPackage__Script_MovableBakedGI();
// End Cross Module References

// Begin Class UMovableBakedGIFunctionLibrary Function EnableStaticDDGIPluginGIMode
struct Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_EnableStaticDDGIPluginGIMode_Statics
{
	struct MovableBakedGIFunctionLibrary_eventEnableStaticDDGIPluginGIMode_Parms
	{
		bool bEnable;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Static DDGI" },
		{ "ModuleRelativePath", "Public/MovableBakedGIFunctionLibrary.h" },
	};
#endif // WITH_METADATA
	static void NewProp_bEnable_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bEnable;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
void Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_EnableStaticDDGIPluginGIMode_Statics::NewProp_bEnable_SetBit(void* Obj)
{
	((MovableBakedGIFunctionLibrary_eventEnableStaticDDGIPluginGIMode_Parms*)Obj)->bEnable = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_EnableStaticDDGIPluginGIMode_Statics::NewProp_bEnable = { "bEnable", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(MovableBakedGIFunctionLibrary_eventEnableStaticDDGIPluginGIMode_Parms), &Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_EnableStaticDDGIPluginGIMode_Statics::NewProp_bEnable_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_EnableStaticDDGIPluginGIMode_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_EnableStaticDDGIPluginGIMode_Statics::NewProp_bEnable,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_EnableStaticDDGIPluginGIMode_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_EnableStaticDDGIPluginGIMode_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_UMovableBakedGIFunctionLibrary, nullptr, "EnableStaticDDGIPluginGIMode", nullptr, nullptr, Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_EnableStaticDDGIPluginGIMode_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_EnableStaticDDGIPluginGIMode_Statics::PropPointers), sizeof(Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_EnableStaticDDGIPluginGIMode_Statics::MovableBakedGIFunctionLibrary_eventEnableStaticDDGIPluginGIMode_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_EnableStaticDDGIPluginGIMode_Statics::Function_MetaDataParams), Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_EnableStaticDDGIPluginGIMode_Statics::Function_MetaDataParams) };
static_assert(sizeof(Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_EnableStaticDDGIPluginGIMode_Statics::MovableBakedGIFunctionLibrary_eventEnableStaticDDGIPluginGIMode_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_EnableStaticDDGIPluginGIMode()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_EnableStaticDDGIPluginGIMode_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UMovableBakedGIFunctionLibrary::execEnableStaticDDGIPluginGIMode)
{
	P_GET_UBOOL(Z_Param_bEnable);
	P_FINISH;
	P_NATIVE_BEGIN;
	UMovableBakedGIFunctionLibrary::EnableStaticDDGIPluginGIMode(Z_Param_bEnable);
	P_NATIVE_END;
}
// End Class UMovableBakedGIFunctionLibrary Function EnableStaticDDGIPluginGIMode

// Begin Class UMovableBakedGIFunctionLibrary Function IsProjectUsingPluginGI
struct Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_IsProjectUsingPluginGI_Statics
{
	struct MovableBakedGIFunctionLibrary_eventIsProjectUsingPluginGI_Parms
	{
		bool ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Static DDGI" },
		{ "ModuleRelativePath", "Public/MovableBakedGIFunctionLibrary.h" },
	};
#endif // WITH_METADATA
	static void NewProp_ReturnValue_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
void Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_IsProjectUsingPluginGI_Statics::NewProp_ReturnValue_SetBit(void* Obj)
{
	((MovableBakedGIFunctionLibrary_eventIsProjectUsingPluginGI_Parms*)Obj)->ReturnValue = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_IsProjectUsingPluginGI_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(MovableBakedGIFunctionLibrary_eventIsProjectUsingPluginGI_Parms), &Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_IsProjectUsingPluginGI_Statics::NewProp_ReturnValue_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_IsProjectUsingPluginGI_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_IsProjectUsingPluginGI_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_IsProjectUsingPluginGI_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_IsProjectUsingPluginGI_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_UMovableBakedGIFunctionLibrary, nullptr, "IsProjectUsingPluginGI", nullptr, nullptr, Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_IsProjectUsingPluginGI_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_IsProjectUsingPluginGI_Statics::PropPointers), sizeof(Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_IsProjectUsingPluginGI_Statics::MovableBakedGIFunctionLibrary_eventIsProjectUsingPluginGI_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x14022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_IsProjectUsingPluginGI_Statics::Function_MetaDataParams), Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_IsProjectUsingPluginGI_Statics::Function_MetaDataParams) };
static_assert(sizeof(Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_IsProjectUsingPluginGI_Statics::MovableBakedGIFunctionLibrary_eventIsProjectUsingPluginGI_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_IsProjectUsingPluginGI()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_IsProjectUsingPluginGI_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UMovableBakedGIFunctionLibrary::execIsProjectUsingPluginGI)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(bool*)Z_Param__Result=UMovableBakedGIFunctionLibrary::IsProjectUsingPluginGI();
	P_NATIVE_END;
}
// End Class UMovableBakedGIFunctionLibrary Function IsProjectUsingPluginGI

// Begin Class UMovableBakedGIFunctionLibrary Function IsStaticDDGIEnabled
struct Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_IsStaticDDGIEnabled_Statics
{
	struct MovableBakedGIFunctionLibrary_eventIsStaticDDGIEnabled_Parms
	{
		bool ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Static DDGI" },
		{ "ModuleRelativePath", "Public/MovableBakedGIFunctionLibrary.h" },
	};
#endif // WITH_METADATA
	static void NewProp_ReturnValue_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
void Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_IsStaticDDGIEnabled_Statics::NewProp_ReturnValue_SetBit(void* Obj)
{
	((MovableBakedGIFunctionLibrary_eventIsStaticDDGIEnabled_Parms*)Obj)->ReturnValue = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_IsStaticDDGIEnabled_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(MovableBakedGIFunctionLibrary_eventIsStaticDDGIEnabled_Parms), &Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_IsStaticDDGIEnabled_Statics::NewProp_ReturnValue_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_IsStaticDDGIEnabled_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_IsStaticDDGIEnabled_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_IsStaticDDGIEnabled_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_IsStaticDDGIEnabled_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_UMovableBakedGIFunctionLibrary, nullptr, "IsStaticDDGIEnabled", nullptr, nullptr, Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_IsStaticDDGIEnabled_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_IsStaticDDGIEnabled_Statics::PropPointers), sizeof(Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_IsStaticDDGIEnabled_Statics::MovableBakedGIFunctionLibrary_eventIsStaticDDGIEnabled_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x14022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_IsStaticDDGIEnabled_Statics::Function_MetaDataParams), Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_IsStaticDDGIEnabled_Statics::Function_MetaDataParams) };
static_assert(sizeof(Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_IsStaticDDGIEnabled_Statics::MovableBakedGIFunctionLibrary_eventIsStaticDDGIEnabled_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_IsStaticDDGIEnabled()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_IsStaticDDGIEnabled_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UMovableBakedGIFunctionLibrary::execIsStaticDDGIEnabled)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(bool*)Z_Param__Result=UMovableBakedGIFunctionLibrary::IsStaticDDGIEnabled();
	P_NATIVE_END;
}
// End Class UMovableBakedGIFunctionLibrary Function IsStaticDDGIEnabled

// Begin Class UMovableBakedGIFunctionLibrary Function SetStaticDDGIEnabled
struct Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_SetStaticDDGIEnabled_Statics
{
	struct MovableBakedGIFunctionLibrary_eventSetStaticDDGIEnabled_Parms
	{
		bool bEnable;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Static DDGI" },
		{ "ModuleRelativePath", "Public/MovableBakedGIFunctionLibrary.h" },
	};
#endif // WITH_METADATA
	static void NewProp_bEnable_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bEnable;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
void Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_SetStaticDDGIEnabled_Statics::NewProp_bEnable_SetBit(void* Obj)
{
	((MovableBakedGIFunctionLibrary_eventSetStaticDDGIEnabled_Parms*)Obj)->bEnable = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_SetStaticDDGIEnabled_Statics::NewProp_bEnable = { "bEnable", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(MovableBakedGIFunctionLibrary_eventSetStaticDDGIEnabled_Parms), &Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_SetStaticDDGIEnabled_Statics::NewProp_bEnable_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_SetStaticDDGIEnabled_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_SetStaticDDGIEnabled_Statics::NewProp_bEnable,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_SetStaticDDGIEnabled_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_SetStaticDDGIEnabled_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_UMovableBakedGIFunctionLibrary, nullptr, "SetStaticDDGIEnabled", nullptr, nullptr, Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_SetStaticDDGIEnabled_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_SetStaticDDGIEnabled_Statics::PropPointers), sizeof(Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_SetStaticDDGIEnabled_Statics::MovableBakedGIFunctionLibrary_eventSetStaticDDGIEnabled_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_SetStaticDDGIEnabled_Statics::Function_MetaDataParams), Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_SetStaticDDGIEnabled_Statics::Function_MetaDataParams) };
static_assert(sizeof(Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_SetStaticDDGIEnabled_Statics::MovableBakedGIFunctionLibrary_eventSetStaticDDGIEnabled_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_SetStaticDDGIEnabled()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_SetStaticDDGIEnabled_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UMovableBakedGIFunctionLibrary::execSetStaticDDGIEnabled)
{
	P_GET_UBOOL(Z_Param_bEnable);
	P_FINISH;
	P_NATIVE_BEGIN;
	UMovableBakedGIFunctionLibrary::SetStaticDDGIEnabled(Z_Param_bEnable);
	P_NATIVE_END;
}
// End Class UMovableBakedGIFunctionLibrary Function SetStaticDDGIEnabled

// Begin Class UMovableBakedGIFunctionLibrary Function UploadStaticDDGIRenderData
struct Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_UploadStaticDDGIRenderData_Statics
{
	struct MovableBakedGIFunctionLibrary_eventUploadStaticDDGIRenderData_Parms
	{
		UObject* WorldContextObject;
		int32 ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Static DDGI" },
		{ "ModuleRelativePath", "Public/MovableBakedGIFunctionLibrary.h" },
		{ "WorldContext", "WorldContextObject" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FObjectPropertyParams NewProp_WorldContextObject;
	static const UECodeGen_Private::FIntPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_UploadStaticDDGIRenderData_Statics::NewProp_WorldContextObject = { "WorldContextObject", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(MovableBakedGIFunctionLibrary_eventUploadStaticDDGIRenderData_Parms, WorldContextObject), Z_Construct_UClass_UObject_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FIntPropertyParams Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_UploadStaticDDGIRenderData_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(MovableBakedGIFunctionLibrary_eventUploadStaticDDGIRenderData_Parms, ReturnValue), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_UploadStaticDDGIRenderData_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_UploadStaticDDGIRenderData_Statics::NewProp_WorldContextObject,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_UploadStaticDDGIRenderData_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_UploadStaticDDGIRenderData_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_UploadStaticDDGIRenderData_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_UMovableBakedGIFunctionLibrary, nullptr, "UploadStaticDDGIRenderData", nullptr, nullptr, Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_UploadStaticDDGIRenderData_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_UploadStaticDDGIRenderData_Statics::PropPointers), sizeof(Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_UploadStaticDDGIRenderData_Statics::MovableBakedGIFunctionLibrary_eventUploadStaticDDGIRenderData_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_UploadStaticDDGIRenderData_Statics::Function_MetaDataParams), Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_UploadStaticDDGIRenderData_Statics::Function_MetaDataParams) };
static_assert(sizeof(Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_UploadStaticDDGIRenderData_Statics::MovableBakedGIFunctionLibrary_eventUploadStaticDDGIRenderData_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_UploadStaticDDGIRenderData()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_UploadStaticDDGIRenderData_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UMovableBakedGIFunctionLibrary::execUploadStaticDDGIRenderData)
{
	P_GET_OBJECT(UObject,Z_Param_WorldContextObject);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(int32*)Z_Param__Result=UMovableBakedGIFunctionLibrary::UploadStaticDDGIRenderData(Z_Param_WorldContextObject);
	P_NATIVE_END;
}
// End Class UMovableBakedGIFunctionLibrary Function UploadStaticDDGIRenderData

// Begin Class UMovableBakedGIFunctionLibrary
void UMovableBakedGIFunctionLibrary::StaticRegisterNativesUMovableBakedGIFunctionLibrary()
{
	UClass* Class = UMovableBakedGIFunctionLibrary::StaticClass();
	static const FNameNativePtrPair Funcs[] = {
		{ "EnableStaticDDGIPluginGIMode", &UMovableBakedGIFunctionLibrary::execEnableStaticDDGIPluginGIMode },
		{ "IsProjectUsingPluginGI", &UMovableBakedGIFunctionLibrary::execIsProjectUsingPluginGI },
		{ "IsStaticDDGIEnabled", &UMovableBakedGIFunctionLibrary::execIsStaticDDGIEnabled },
		{ "SetStaticDDGIEnabled", &UMovableBakedGIFunctionLibrary::execSetStaticDDGIEnabled },
		{ "UploadStaticDDGIRenderData", &UMovableBakedGIFunctionLibrary::execUploadStaticDDGIRenderData },
	};
	FNativeFunctionRegistrar::RegisterFunctions(Class, Funcs, UE_ARRAY_COUNT(Funcs));
}
IMPLEMENT_CLASS_NO_AUTO_REGISTRATION(UMovableBakedGIFunctionLibrary);
UClass* Z_Construct_UClass_UMovableBakedGIFunctionLibrary_NoRegister()
{
	return UMovableBakedGIFunctionLibrary::StaticClass();
}
struct Z_Construct_UClass_UMovableBakedGIFunctionLibrary_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
		{ "IncludePath", "MovableBakedGIFunctionLibrary.h" },
		{ "ModuleRelativePath", "Public/MovableBakedGIFunctionLibrary.h" },
	};
#endif // WITH_METADATA
	static UObject* (*const DependentSingletons[])();
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_EnableStaticDDGIPluginGIMode, "EnableStaticDDGIPluginGIMode" }, // 1564755964
		{ &Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_IsProjectUsingPluginGI, "IsProjectUsingPluginGI" }, // 2358402556
		{ &Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_IsStaticDDGIEnabled, "IsStaticDDGIEnabled" }, // 2137637665
		{ &Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_SetStaticDDGIEnabled, "SetStaticDDGIEnabled" }, // 331556278
		{ &Z_Construct_UFunction_UMovableBakedGIFunctionLibrary_UploadStaticDDGIRenderData, "UploadStaticDDGIRenderData" }, // 1003257424
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<UMovableBakedGIFunctionLibrary>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
};
UObject* (*const Z_Construct_UClass_UMovableBakedGIFunctionLibrary_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_UBlueprintFunctionLibrary,
	(UObject* (*)())Z_Construct_UPackage__Script_MovableBakedGI,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_UMovableBakedGIFunctionLibrary_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_UMovableBakedGIFunctionLibrary_Statics::ClassParams = {
	&UMovableBakedGIFunctionLibrary::StaticClass,
	nullptr,
	&StaticCppClassTypeInfo,
	DependentSingletons,
	FuncInfo,
	nullptr,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	UE_ARRAY_COUNT(FuncInfo),
	0,
	0,
	0x001000A0u,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_UMovableBakedGIFunctionLibrary_Statics::Class_MetaDataParams), Z_Construct_UClass_UMovableBakedGIFunctionLibrary_Statics::Class_MetaDataParams)
};
UClass* Z_Construct_UClass_UMovableBakedGIFunctionLibrary()
{
	if (!Z_Registration_Info_UClass_UMovableBakedGIFunctionLibrary.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_UMovableBakedGIFunctionLibrary.OuterSingleton, Z_Construct_UClass_UMovableBakedGIFunctionLibrary_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_UMovableBakedGIFunctionLibrary.OuterSingleton;
}
template<> MOVABLEBAKEDGI_API UClass* StaticClass<UMovableBakedGIFunctionLibrary>()
{
	return UMovableBakedGIFunctionLibrary::StaticClass();
}
UMovableBakedGIFunctionLibrary::UMovableBakedGIFunctionLibrary(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer) {}
DEFINE_VTABLE_PTR_HELPER_CTOR(UMovableBakedGIFunctionLibrary);
UMovableBakedGIFunctionLibrary::~UMovableBakedGIFunctionLibrary() {}
// End Class UMovableBakedGIFunctionLibrary

// Begin Registration
struct Z_CompiledInDeferFile_FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MovableBakedGIFunctionLibrary_h_Statics
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_UMovableBakedGIFunctionLibrary, UMovableBakedGIFunctionLibrary::StaticClass, TEXT("UMovableBakedGIFunctionLibrary"), &Z_Registration_Info_UClass_UMovableBakedGIFunctionLibrary, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(UMovableBakedGIFunctionLibrary), 2432746121U) },
	};
};
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MovableBakedGIFunctionLibrary_h_3584945183(TEXT("/Script/MovableBakedGI"),
	Z_CompiledInDeferFile_FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MovableBakedGIFunctionLibrary_h_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MovableBakedGIFunctionLibrary_h_Statics::ClassInfo),
	nullptr, 0,
	nullptr, 0);
// End Registration
PRAGMA_ENABLE_DEPRECATION_WARNINGS
