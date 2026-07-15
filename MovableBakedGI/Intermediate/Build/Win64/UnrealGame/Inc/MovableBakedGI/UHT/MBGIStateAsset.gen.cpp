// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "MovableBakedGI/Public/MBGIStateAsset.h"
#include "MovableBakedGI/Public/MBGIStaticDDGIAsset.h"
PRAGMA_DISABLE_DEPRECATION_WARNINGS
void EmptyLinkFunctionForGeneratedCodeMBGIStateAsset() {}

// Begin Cross Module References
ENGINE_API UClass* Z_Construct_UClass_UDataAsset();
MOVABLEBAKEDGI_API UClass* Z_Construct_UClass_UMBGIStateAsset();
MOVABLEBAKEDGI_API UClass* Z_Construct_UClass_UMBGIStateAsset_NoRegister();
MOVABLEBAKEDGI_API UScriptStruct* Z_Construct_UScriptStruct_FMBGIDDGIState();
UPackage* Z_Construct_UPackage__Script_MovableBakedGI();
// End Cross Module References

// Begin Class UMBGIStateAsset
void UMBGIStateAsset::StaticRegisterNativesUMBGIStateAsset()
{
}
IMPLEMENT_CLASS_NO_AUTO_REGISTRATION(UMBGIStateAsset);
UClass* Z_Construct_UClass_UMBGIStateAsset_NoRegister()
{
	return UMBGIStateAsset::StaticClass();
}
struct Z_Construct_UClass_UMBGIStateAsset_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
		{ "BlueprintType", "true" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * One baked Static DDGI lighting state as a standalone, draggable asset. Create these (or let a bake create\n * one automatically) and drag them into a UMBGIStaticDDGIAsset's \"State Assets\" list; the volume selects\n * among them by State A / State B index. Self-describing: the state name and bake metadata (grid, transform,\n * time, ray/bounce counts) show on the asset, while the large octahedral atlases are stored but hidden from\n * the details panel. The layout the state must match (probe grid, extent, oct sizes) still lives on the\n * owning UMBGIStaticDDGIAsset; BakedProbeCounts guards against mixing states baked at a different grid.\n */" },
#endif
		{ "IncludePath", "MBGIStateAsset.h" },
		{ "ModuleRelativePath", "Public/MBGIStateAsset.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "One baked Static DDGI lighting state as a standalone, draggable asset. Create these (or let a bake create\none automatically) and drag them into a UMBGIStaticDDGIAsset's \"State Assets\" list; the volume selects\namong them by State A / State B index. Self-describing: the state name and bake metadata (grid, transform,\ntime, ray/bounce counts) show on the asset, while the large octahedral atlases are stored but hidden from\nthe details panel. The layout the state must match (probe grid, extent, oct sizes) still lives on the\nowning UMBGIStaticDDGIAsset; BakedProbeCounts guards against mixing states baked at a different grid." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_State_MetaData[] = {
		{ "Category", "Static DDGI State" },
		{ "ModuleRelativePath", "Public/MBGIStateAsset.h" },
		{ "ShowOnlyInnerProperties", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStructPropertyParams NewProp_State;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static UObject* (*const DependentSingletons[])();
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<UMBGIStateAsset>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
};
const UECodeGen_Private::FStructPropertyParams Z_Construct_UClass_UMBGIStateAsset_Statics::NewProp_State = { "State", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIStateAsset, State), Z_Construct_UScriptStruct_FMBGIDDGIState, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_State_MetaData), NewProp_State_MetaData) }; // 74446328
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UClass_UMBGIStateAsset_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIStateAsset_Statics::NewProp_State,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_UMBGIStateAsset_Statics::PropPointers) < 2048);
UObject* (*const Z_Construct_UClass_UMBGIStateAsset_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_UDataAsset,
	(UObject* (*)())Z_Construct_UPackage__Script_MovableBakedGI,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_UMBGIStateAsset_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_UMBGIStateAsset_Statics::ClassParams = {
	&UMBGIStateAsset::StaticClass,
	nullptr,
	&StaticCppClassTypeInfo,
	DependentSingletons,
	nullptr,
	Z_Construct_UClass_UMBGIStateAsset_Statics::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	0,
	UE_ARRAY_COUNT(Z_Construct_UClass_UMBGIStateAsset_Statics::PropPointers),
	0,
	0x001000A0u,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_UMBGIStateAsset_Statics::Class_MetaDataParams), Z_Construct_UClass_UMBGIStateAsset_Statics::Class_MetaDataParams)
};
UClass* Z_Construct_UClass_UMBGIStateAsset()
{
	if (!Z_Registration_Info_UClass_UMBGIStateAsset.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_UMBGIStateAsset.OuterSingleton, Z_Construct_UClass_UMBGIStateAsset_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_UMBGIStateAsset.OuterSingleton;
}
template<> MOVABLEBAKEDGI_API UClass* StaticClass<UMBGIStateAsset>()
{
	return UMBGIStateAsset::StaticClass();
}
UMBGIStateAsset::UMBGIStateAsset(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer) {}
DEFINE_VTABLE_PTR_HELPER_CTOR(UMBGIStateAsset);
UMBGIStateAsset::~UMBGIStateAsset() {}
// End Class UMBGIStateAsset

// Begin Registration
struct Z_CompiledInDeferFile_FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MBGIStateAsset_h_Statics
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_UMBGIStateAsset, UMBGIStateAsset::StaticClass, TEXT("UMBGIStateAsset"), &Z_Registration_Info_UClass_UMBGIStateAsset, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(UMBGIStateAsset), 1912569436U) },
	};
};
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MBGIStateAsset_h_17650179(TEXT("/Script/MovableBakedGI"),
	Z_CompiledInDeferFile_FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MBGIStateAsset_h_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MBGIStateAsset_h_Statics::ClassInfo),
	nullptr, 0,
	nullptr, 0);
// End Registration
PRAGMA_ENABLE_DEPRECATION_WARNINGS
