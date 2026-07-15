// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "MovableBakedGI/Public/MovableBakedGIVolumeActor.h"
PRAGMA_DISABLE_DEPRECATION_WARNINGS
void EmptyLinkFunctionForGeneratedCodeMovableBakedGIVolumeActor() {}

// Begin Cross Module References
ENGINE_API UClass* Z_Construct_UClass_AActor();
ENGINE_API UClass* Z_Construct_UClass_UBoxComponent_NoRegister();
MOVABLEBAKEDGI_API UClass* Z_Construct_UClass_AMovableBakedGIVolumeActor();
MOVABLEBAKEDGI_API UClass* Z_Construct_UClass_AMovableBakedGIVolumeActor_NoRegister();
MOVABLEBAKEDGI_API UClass* Z_Construct_UClass_UMovableBakedGIVolumeComponent_NoRegister();
UPackage* Z_Construct_UPackage__Script_MovableBakedGI();
// End Cross Module References

// Begin Class AMovableBakedGIVolumeActor Function UpdateBoundsPreview
struct Z_Construct_UFunction_AMovableBakedGIVolumeActor_UpdateBoundsPreview_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Static DDGI" },
		{ "ModuleRelativePath", "Public/MovableBakedGIVolumeActor.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_AMovableBakedGIVolumeActor_UpdateBoundsPreview_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_AMovableBakedGIVolumeActor, nullptr, "UpdateBoundsPreview", nullptr, nullptr, nullptr, 0, 0, RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_AMovableBakedGIVolumeActor_UpdateBoundsPreview_Statics::Function_MetaDataParams), Z_Construct_UFunction_AMovableBakedGIVolumeActor_UpdateBoundsPreview_Statics::Function_MetaDataParams) };
UFunction* Z_Construct_UFunction_AMovableBakedGIVolumeActor_UpdateBoundsPreview()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_AMovableBakedGIVolumeActor_UpdateBoundsPreview_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(AMovableBakedGIVolumeActor::execUpdateBoundsPreview)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->UpdateBoundsPreview();
	P_NATIVE_END;
}
// End Class AMovableBakedGIVolumeActor Function UpdateBoundsPreview

// Begin Class AMovableBakedGIVolumeActor
void AMovableBakedGIVolumeActor::StaticRegisterNativesAMovableBakedGIVolumeActor()
{
	UClass* Class = AMovableBakedGIVolumeActor::StaticClass();
	static const FNameNativePtrPair Funcs[] = {
		{ "UpdateBoundsPreview", &AMovableBakedGIVolumeActor::execUpdateBoundsPreview },
	};
	FNativeFunctionRegistrar::RegisterFunctions(Class, Funcs, UE_ARRAY_COUNT(Funcs));
}
IMPLEMENT_CLASS_NO_AUTO_REGISTRATION(AMovableBakedGIVolumeActor);
UClass* Z_Construct_UClass_AMovableBakedGIVolumeActor_NoRegister()
{
	return AMovableBakedGIVolumeActor::StaticClass();
}
struct Z_Construct_UClass_AMovableBakedGIVolumeActor_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
		{ "IncludePath", "MovableBakedGIVolumeActor.h" },
		{ "ModuleRelativePath", "Public/MovableBakedGIVolumeActor.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_GIVolume_MetaData[] = {
		{ "Category", "Static DDGI" },
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Public/MovableBakedGIVolumeActor.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BoundsPreview_MetaData[] = {
		{ "Category", "Static DDGI" },
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Public/MovableBakedGIVolumeActor.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FObjectPropertyParams NewProp_GIVolume;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_BoundsPreview;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static UObject* (*const DependentSingletons[])();
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_AMovableBakedGIVolumeActor_UpdateBoundsPreview, "UpdateBoundsPreview" }, // 2634860594
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<AMovableBakedGIVolumeActor>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
};
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_AMovableBakedGIVolumeActor_Statics::NewProp_GIVolume = { "GIVolume", nullptr, (EPropertyFlags)0x01140000000a001d, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AMovableBakedGIVolumeActor, GIVolume), Z_Construct_UClass_UMovableBakedGIVolumeComponent_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_GIVolume_MetaData), NewProp_GIVolume_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_AMovableBakedGIVolumeActor_Statics::NewProp_BoundsPreview = { "BoundsPreview", nullptr, (EPropertyFlags)0x01140000000a001d, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AMovableBakedGIVolumeActor, BoundsPreview), Z_Construct_UClass_UBoxComponent_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BoundsPreview_MetaData), NewProp_BoundsPreview_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UClass_AMovableBakedGIVolumeActor_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AMovableBakedGIVolumeActor_Statics::NewProp_GIVolume,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AMovableBakedGIVolumeActor_Statics::NewProp_BoundsPreview,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_AMovableBakedGIVolumeActor_Statics::PropPointers) < 2048);
UObject* (*const Z_Construct_UClass_AMovableBakedGIVolumeActor_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_AActor,
	(UObject* (*)())Z_Construct_UPackage__Script_MovableBakedGI,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_AMovableBakedGIVolumeActor_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_AMovableBakedGIVolumeActor_Statics::ClassParams = {
	&AMovableBakedGIVolumeActor::StaticClass,
	"Engine",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	FuncInfo,
	Z_Construct_UClass_AMovableBakedGIVolumeActor_Statics::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	UE_ARRAY_COUNT(FuncInfo),
	UE_ARRAY_COUNT(Z_Construct_UClass_AMovableBakedGIVolumeActor_Statics::PropPointers),
	0,
	0x009000A4u,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_AMovableBakedGIVolumeActor_Statics::Class_MetaDataParams), Z_Construct_UClass_AMovableBakedGIVolumeActor_Statics::Class_MetaDataParams)
};
UClass* Z_Construct_UClass_AMovableBakedGIVolumeActor()
{
	if (!Z_Registration_Info_UClass_AMovableBakedGIVolumeActor.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_AMovableBakedGIVolumeActor.OuterSingleton, Z_Construct_UClass_AMovableBakedGIVolumeActor_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_AMovableBakedGIVolumeActor.OuterSingleton;
}
template<> MOVABLEBAKEDGI_API UClass* StaticClass<AMovableBakedGIVolumeActor>()
{
	return AMovableBakedGIVolumeActor::StaticClass();
}
DEFINE_VTABLE_PTR_HELPER_CTOR(AMovableBakedGIVolumeActor);
AMovableBakedGIVolumeActor::~AMovableBakedGIVolumeActor() {}
// End Class AMovableBakedGIVolumeActor

// Begin Registration
struct Z_CompiledInDeferFile_FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MovableBakedGIVolumeActor_h_Statics
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_AMovableBakedGIVolumeActor, AMovableBakedGIVolumeActor::StaticClass, TEXT("AMovableBakedGIVolumeActor"), &Z_Registration_Info_UClass_AMovableBakedGIVolumeActor, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(AMovableBakedGIVolumeActor), 4039443958U) },
	};
};
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MovableBakedGIVolumeActor_h_317407069(TEXT("/Script/MovableBakedGI"),
	Z_CompiledInDeferFile_FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MovableBakedGIVolumeActor_h_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MovableBakedGIVolumeActor_h_Statics::ClassInfo),
	nullptr, 0,
	nullptr, 0);
// End Registration
PRAGMA_ENABLE_DEPRECATION_WARNINGS
