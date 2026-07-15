// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "MovableBakedGI/Public/MBGIStaticDDGIAsset.h"
PRAGMA_DISABLE_DEPRECATION_WARNINGS
void EmptyLinkFunctionForGeneratedCodeMBGIStaticDDGIAsset() {}

// Begin Cross Module References
COREUOBJECT_API UScriptStruct* Z_Construct_UScriptStruct_FDateTime();
COREUOBJECT_API UScriptStruct* Z_Construct_UScriptStruct_FGuid();
COREUOBJECT_API UScriptStruct* Z_Construct_UScriptStruct_FIntPoint();
COREUOBJECT_API UScriptStruct* Z_Construct_UScriptStruct_FIntVector();
COREUOBJECT_API UScriptStruct* Z_Construct_UScriptStruct_FTransform();
COREUOBJECT_API UScriptStruct* Z_Construct_UScriptStruct_FVector();
ENGINE_API UClass* Z_Construct_UClass_UDataAsset();
MOVABLEBAKEDGI_API UClass* Z_Construct_UClass_UMBGIStateAsset_NoRegister();
MOVABLEBAKEDGI_API UClass* Z_Construct_UClass_UMBGIStaticDDGIAsset();
MOVABLEBAKEDGI_API UClass* Z_Construct_UClass_UMBGIStaticDDGIAsset_NoRegister();
MOVABLEBAKEDGI_API UEnum* Z_Construct_UEnum_MovableBakedGI_EMBGIAtlasFormat();
MOVABLEBAKEDGI_API UScriptStruct* Z_Construct_UScriptStruct_FMBGIDDGIState();
UPackage* Z_Construct_UPackage__Script_MovableBakedGI();
// End Cross Module References

// Begin Enum EMBGIAtlasFormat
static FEnumRegistrationInfo Z_Registration_Info_UEnum_EMBGIAtlasFormat;
static UEnum* EMBGIAtlasFormat_StaticEnum()
{
	if (!Z_Registration_Info_UEnum_EMBGIAtlasFormat.OuterSingleton)
	{
		Z_Registration_Info_UEnum_EMBGIAtlasFormat.OuterSingleton = GetStaticEnum(Z_Construct_UEnum_MovableBakedGI_EMBGIAtlasFormat, (UObject*)Z_Construct_UPackage__Script_MovableBakedGI(), TEXT("EMBGIAtlasFormat"));
	}
	return Z_Registration_Info_UEnum_EMBGIAtlasFormat.OuterSingleton;
}
template<> MOVABLEBAKEDGI_API UEnum* StaticEnum<EMBGIAtlasFormat>()
{
	return EMBGIAtlasFormat_StaticEnum();
}
struct Z_Construct_UEnum_MovableBakedGI_EMBGIAtlasFormat_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Enum_MetaDataParams[] = {
		{ "BC6H.DisplayName", "BC6H (HDR, RGB)" },
		{ "BC6H.Name", "EMBGIAtlasFormat::BC6H" },
		{ "BC7.DisplayName", "BC7 (LDR, RGBA)" },
		{ "BC7.Name", "EMBGIAtlasFormat::BC7" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Stored pixel format of a baked atlas byte array. Uncompressed is the raw RGBA16F the bake produces; the\n *  block-compressed formats (opt-in via the bake setting) cut asset size + VRAM ~8x and sample identically in\n *  the shader (hardware bilinear on BC). Irradiance uses BC6H (HDR RGB); distance uses BC7 (LDR [0,1] moments). */" },
#endif
		{ "ModuleRelativePath", "Public/MBGIStaticDDGIAsset.h" },
		{ "RGBA16F.DisplayName", "Uncompressed RGBA16F" },
		{ "RGBA16F.Name", "EMBGIAtlasFormat::RGBA16F" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Stored pixel format of a baked atlas byte array. Uncompressed is the raw RGBA16F the bake produces; the\nblock-compressed formats (opt-in via the bake setting) cut asset size + VRAM ~8x and sample identically in\nthe shader (hardware bilinear on BC). Irradiance uses BC6H (HDR RGB); distance uses BC7 (LDR [0,1] moments)." },
#endif
	};
#endif // WITH_METADATA
	static constexpr UECodeGen_Private::FEnumeratorParam Enumerators[] = {
		{ "EMBGIAtlasFormat::RGBA16F", (int64)EMBGIAtlasFormat::RGBA16F },
		{ "EMBGIAtlasFormat::BC6H", (int64)EMBGIAtlasFormat::BC6H },
		{ "EMBGIAtlasFormat::BC7", (int64)EMBGIAtlasFormat::BC7 },
	};
	static const UECodeGen_Private::FEnumParams EnumParams;
};
const UECodeGen_Private::FEnumParams Z_Construct_UEnum_MovableBakedGI_EMBGIAtlasFormat_Statics::EnumParams = {
	(UObject*(*)())Z_Construct_UPackage__Script_MovableBakedGI,
	nullptr,
	"EMBGIAtlasFormat",
	"EMBGIAtlasFormat",
	Z_Construct_UEnum_MovableBakedGI_EMBGIAtlasFormat_Statics::Enumerators,
	RF_Public|RF_Transient|RF_MarkAsNative,
	UE_ARRAY_COUNT(Z_Construct_UEnum_MovableBakedGI_EMBGIAtlasFormat_Statics::Enumerators),
	EEnumFlags::None,
	(uint8)UEnum::ECppForm::EnumClass,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UEnum_MovableBakedGI_EMBGIAtlasFormat_Statics::Enum_MetaDataParams), Z_Construct_UEnum_MovableBakedGI_EMBGIAtlasFormat_Statics::Enum_MetaDataParams)
};
UEnum* Z_Construct_UEnum_MovableBakedGI_EMBGIAtlasFormat()
{
	if (!Z_Registration_Info_UEnum_EMBGIAtlasFormat.InnerSingleton)
	{
		UECodeGen_Private::ConstructUEnum(Z_Registration_Info_UEnum_EMBGIAtlasFormat.InnerSingleton, Z_Construct_UEnum_MovableBakedGI_EMBGIAtlasFormat_Statics::EnumParams);
	}
	return Z_Registration_Info_UEnum_EMBGIAtlasFormat.InnerSingleton;
}
// End Enum EMBGIAtlasFormat

// Begin ScriptStruct FMBGIDDGIState
static FStructRegistrationInfo Z_Registration_Info_UScriptStruct_MBGIDDGIState;
class UScriptStruct* FMBGIDDGIState::StaticStruct()
{
	if (!Z_Registration_Info_UScriptStruct_MBGIDDGIState.OuterSingleton)
	{
		Z_Registration_Info_UScriptStruct_MBGIDDGIState.OuterSingleton = GetStaticStruct(Z_Construct_UScriptStruct_FMBGIDDGIState, (UObject*)Z_Construct_UPackage__Script_MovableBakedGI(), TEXT("MBGIDDGIState"));
	}
	return Z_Registration_Info_UScriptStruct_MBGIDDGIState.OuterSingleton;
}
template<> MOVABLEBAKEDGI_API UScriptStruct* StaticStruct<FMBGIDDGIState>()
{
	return FMBGIDDGIState::StaticStruct();
}
struct Z_Construct_UScriptStruct_FMBGIDDGIState_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Struct_MetaDataParams[] = {
		{ "BlueprintType", "true" },
		{ "ModuleRelativePath", "Public/MBGIStaticDDGIAsset.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_StateName_MetaData[] = {
		{ "Category", "Static DDGI" },
		{ "ModuleRelativePath", "Public/MBGIStaticDDGIAsset.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_IrradianceData_MetaData[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Flattened irradiance octahedral atlas bytes. One bordered tile per probe. Raw = RGBA16F (8 bytes/texel);\n     *  when IrradianceFormat is BC6H these are 4x4 block-compressed bytes (16 bytes/block). */" },
#endif
		{ "ModuleRelativePath", "Public/MBGIStaticDDGIAsset.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Flattened irradiance octahedral atlas bytes. One bordered tile per probe. Raw = RGBA16F (8 bytes/texel);\nwhen IrradianceFormat is BC6H these are 4x4 block-compressed bytes (16 bytes/block)." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DistanceData_MetaData[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Flattened distance/visibility octahedral atlas bytes. R=mean/max, G=meanSq/max^2, B=hit ratio, A=1.\n     *  Raw = RGBA16F (8 bytes/texel); when DistanceFormat is BC7 these are 4x4 block-compressed bytes (16/block). */" },
#endif
		{ "ModuleRelativePath", "Public/MBGIStaticDDGIAsset.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Flattened distance/visibility octahedral atlas bytes. R=mean/max, G=meanSq/max^2, B=hit ratio, A=1.\nRaw = RGBA16F (8 bytes/texel); when DistanceFormat is BC7 these are 4x4 block-compressed bytes (16/block)." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_IrradianceFormat_MetaData[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Pixel format the IrradianceData bytes are stored in (RGBA16F or BC6H). Set by the bake; drives the runtime\n     *  texture format. Absent on legacy assets = defaults to RGBA16F (correct for everything baked before compression). */" },
#endif
		{ "ModuleRelativePath", "Public/MBGIStaticDDGIAsset.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Pixel format the IrradianceData bytes are stored in (RGBA16F or BC6H). Set by the bake; drives the runtime\ntexture format. Absent on legacy assets = defaults to RGBA16F (correct for everything baked before compression)." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DistanceFormat_MetaData[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Pixel format the DistanceData bytes are stored in (RGBA16F or BC7). Set by the bake. Legacy default RGBA16F. */" },
#endif
		{ "ModuleRelativePath", "Public/MBGIStaticDDGIAsset.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Pixel format the DistanceData bytes are stored in (RGBA16F or BC7). Set by the bake. Legacy default RGBA16F." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ProbeOffsetData_MetaData[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Optional per-probe relocation, one RGBA16F texel per probe (xyz = world offset cm, w = active). Empty = probes on grid. */" },
#endif
		{ "ModuleRelativePath", "Public/MBGIStaticDDGIAsset.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Optional per-probe relocation, one RGBA16F texel per probe (xyz = world offset cm, w = active). Empty = probes on grid." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BakeGuid_MetaData[] = {
		{ "Category", "Static DDGI|Bake Metadata" },
		{ "ModuleRelativePath", "Public/MBGIStaticDDGIAsset.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BakeTime_MetaData[] = {
		{ "Category", "Static DDGI|Bake Metadata" },
		{ "ModuleRelativePath", "Public/MBGIStaticDDGIAsset.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BakedVolumeTransform_MetaData[] = {
		{ "Category", "Static DDGI|Bake Metadata" },
		{ "ModuleRelativePath", "Public/MBGIStaticDDGIAsset.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BakedProbeCounts_MetaData[] = {
		{ "Category", "Static DDGI|Bake Metadata" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Probe grid this state was actually baked at. Guards against blending/showing states baked at a\n     *  different layout: ProbeCounts is asset-wide but each state stores its own atlas, and a state baked at\n     *  a different grid - even the same total with a different X/Y/Z split - reads back scrambled through the\n     *  current addressing. Zero = legacy/unknown (baked before this field; falls back to the byte-size guard). */" },
#endif
		{ "ModuleRelativePath", "Public/MBGIStaticDDGIAsset.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Probe grid this state was actually baked at. Guards against blending/showing states baked at a\ndifferent layout: ProbeCounts is asset-wide but each state stores its own atlas, and a state baked at\na different grid - even the same total with a different X/Y/Z split - reads back scrambled through the\ncurrent addressing. Zero = legacy/unknown (baked before this field; falls back to the byte-size guard)." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DataHash_MetaData[] = {
		{ "Category", "Static DDGI|Bake Metadata" },
		{ "ModuleRelativePath", "Public/MBGIStaticDDGIAsset.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_RaysPerProbe_MetaData[] = {
		{ "Category", "Static DDGI|Bake Metadata" },
		{ "ModuleRelativePath", "Public/MBGIStaticDDGIAsset.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BounceCount_MetaData[] = {
		{ "Category", "Static DDGI|Bake Metadata" },
		{ "ModuleRelativePath", "Public/MBGIStaticDDGIAsset.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_RandomSeed_MetaData[] = {
		{ "Category", "Static DDGI|Bake Metadata" },
		{ "ModuleRelativePath", "Public/MBGIStaticDDGIAsset.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FNamePropertyParams NewProp_StateName;
	static const UECodeGen_Private::FBytePropertyParams NewProp_IrradianceData_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_IrradianceData;
	static const UECodeGen_Private::FBytePropertyParams NewProp_DistanceData_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_DistanceData;
	static const UECodeGen_Private::FBytePropertyParams NewProp_IrradianceFormat_Underlying;
	static const UECodeGen_Private::FEnumPropertyParams NewProp_IrradianceFormat;
	static const UECodeGen_Private::FBytePropertyParams NewProp_DistanceFormat_Underlying;
	static const UECodeGen_Private::FEnumPropertyParams NewProp_DistanceFormat;
	static const UECodeGen_Private::FBytePropertyParams NewProp_ProbeOffsetData_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_ProbeOffsetData;
	static const UECodeGen_Private::FStructPropertyParams NewProp_BakeGuid;
	static const UECodeGen_Private::FStructPropertyParams NewProp_BakeTime;
	static const UECodeGen_Private::FStructPropertyParams NewProp_BakedVolumeTransform;
	static const UECodeGen_Private::FStructPropertyParams NewProp_BakedProbeCounts;
	static const UECodeGen_Private::FInt64PropertyParams NewProp_DataHash;
	static const UECodeGen_Private::FIntPropertyParams NewProp_RaysPerProbe;
	static const UECodeGen_Private::FIntPropertyParams NewProp_BounceCount;
	static const UECodeGen_Private::FIntPropertyParams NewProp_RandomSeed;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static void* NewStructOps()
	{
		return (UScriptStruct::ICppStructOps*)new UScriptStruct::TCppStructOps<FMBGIDDGIState>();
	}
	static const UECodeGen_Private::FStructParams StructParams;
};
const UECodeGen_Private::FNamePropertyParams Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewProp_StateName = { "StateName", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Name, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FMBGIDDGIState, StateName), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_StateName_MetaData), NewProp_StateName_MetaData) };
const UECodeGen_Private::FBytePropertyParams Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewProp_IrradianceData_Inner = { "IrradianceData", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Byte, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, nullptr, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FArrayPropertyParams Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewProp_IrradianceData = { "IrradianceData", nullptr, (EPropertyFlags)0x0010000000000000, UECodeGen_Private::EPropertyGenFlags::Array, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FMBGIDDGIState, IrradianceData), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_IrradianceData_MetaData), NewProp_IrradianceData_MetaData) };
const UECodeGen_Private::FBytePropertyParams Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewProp_DistanceData_Inner = { "DistanceData", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Byte, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, nullptr, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FArrayPropertyParams Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewProp_DistanceData = { "DistanceData", nullptr, (EPropertyFlags)0x0010000000000000, UECodeGen_Private::EPropertyGenFlags::Array, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FMBGIDDGIState, DistanceData), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DistanceData_MetaData), NewProp_DistanceData_MetaData) };
const UECodeGen_Private::FBytePropertyParams Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewProp_IrradianceFormat_Underlying = { "UnderlyingType", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Byte, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, nullptr, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FEnumPropertyParams Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewProp_IrradianceFormat = { "IrradianceFormat", nullptr, (EPropertyFlags)0x0010000000000000, UECodeGen_Private::EPropertyGenFlags::Enum, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FMBGIDDGIState, IrradianceFormat), Z_Construct_UEnum_MovableBakedGI_EMBGIAtlasFormat, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_IrradianceFormat_MetaData), NewProp_IrradianceFormat_MetaData) }; // 503940850
const UECodeGen_Private::FBytePropertyParams Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewProp_DistanceFormat_Underlying = { "UnderlyingType", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Byte, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, nullptr, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FEnumPropertyParams Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewProp_DistanceFormat = { "DistanceFormat", nullptr, (EPropertyFlags)0x0010000000000000, UECodeGen_Private::EPropertyGenFlags::Enum, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FMBGIDDGIState, DistanceFormat), Z_Construct_UEnum_MovableBakedGI_EMBGIAtlasFormat, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DistanceFormat_MetaData), NewProp_DistanceFormat_MetaData) }; // 503940850
const UECodeGen_Private::FBytePropertyParams Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewProp_ProbeOffsetData_Inner = { "ProbeOffsetData", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Byte, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, nullptr, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FArrayPropertyParams Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewProp_ProbeOffsetData = { "ProbeOffsetData", nullptr, (EPropertyFlags)0x0010000000000000, UECodeGen_Private::EPropertyGenFlags::Array, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FMBGIDDGIState, ProbeOffsetData), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ProbeOffsetData_MetaData), NewProp_ProbeOffsetData_MetaData) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewProp_BakeGuid = { "BakeGuid", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FMBGIDDGIState, BakeGuid), Z_Construct_UScriptStruct_FGuid, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BakeGuid_MetaData), NewProp_BakeGuid_MetaData) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewProp_BakeTime = { "BakeTime", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FMBGIDDGIState, BakeTime), Z_Construct_UScriptStruct_FDateTime, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BakeTime_MetaData), NewProp_BakeTime_MetaData) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewProp_BakedVolumeTransform = { "BakedVolumeTransform", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FMBGIDDGIState, BakedVolumeTransform), Z_Construct_UScriptStruct_FTransform, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BakedVolumeTransform_MetaData), NewProp_BakedVolumeTransform_MetaData) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewProp_BakedProbeCounts = { "BakedProbeCounts", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FMBGIDDGIState, BakedProbeCounts), Z_Construct_UScriptStruct_FIntVector, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BakedProbeCounts_MetaData), NewProp_BakedProbeCounts_MetaData) };
const UECodeGen_Private::FInt64PropertyParams Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewProp_DataHash = { "DataHash", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Int64, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FMBGIDDGIState, DataHash), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DataHash_MetaData), NewProp_DataHash_MetaData) };
const UECodeGen_Private::FIntPropertyParams Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewProp_RaysPerProbe = { "RaysPerProbe", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FMBGIDDGIState, RaysPerProbe), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_RaysPerProbe_MetaData), NewProp_RaysPerProbe_MetaData) };
const UECodeGen_Private::FIntPropertyParams Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewProp_BounceCount = { "BounceCount", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FMBGIDDGIState, BounceCount), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BounceCount_MetaData), NewProp_BounceCount_MetaData) };
const UECodeGen_Private::FIntPropertyParams Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewProp_RandomSeed = { "RandomSeed", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FMBGIDDGIState, RandomSeed), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_RandomSeed_MetaData), NewProp_RandomSeed_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewProp_StateName,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewProp_IrradianceData_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewProp_IrradianceData,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewProp_DistanceData_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewProp_DistanceData,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewProp_IrradianceFormat_Underlying,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewProp_IrradianceFormat,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewProp_DistanceFormat_Underlying,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewProp_DistanceFormat,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewProp_ProbeOffsetData_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewProp_ProbeOffsetData,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewProp_BakeGuid,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewProp_BakeTime,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewProp_BakedVolumeTransform,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewProp_BakedProbeCounts,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewProp_DataHash,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewProp_RaysPerProbe,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewProp_BounceCount,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewProp_RandomSeed,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::PropPointers) < 2048);
const UECodeGen_Private::FStructParams Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::StructParams = {
	(UObject* (*)())Z_Construct_UPackage__Script_MovableBakedGI,
	nullptr,
	&NewStructOps,
	"MBGIDDGIState",
	Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::PropPointers,
	UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::PropPointers),
	sizeof(FMBGIDDGIState),
	alignof(FMBGIDDGIState),
	RF_Public|RF_Transient|RF_MarkAsNative,
	EStructFlags(0x00000201),
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::Struct_MetaDataParams), Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::Struct_MetaDataParams)
};
UScriptStruct* Z_Construct_UScriptStruct_FMBGIDDGIState()
{
	if (!Z_Registration_Info_UScriptStruct_MBGIDDGIState.InnerSingleton)
	{
		UECodeGen_Private::ConstructUScriptStruct(Z_Registration_Info_UScriptStruct_MBGIDDGIState.InnerSingleton, Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::StructParams);
	}
	return Z_Registration_Info_UScriptStruct_MBGIDDGIState.InnerSingleton;
}
// End ScriptStruct FMBGIDDGIState

// Begin Class UMBGIStaticDDGIAsset Function GetDistanceAtlasSize
struct Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetDistanceAtlasSize_Statics
{
	struct MBGIStaticDDGIAsset_eventGetDistanceAtlasSize_Parms
	{
		FIntPoint ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Static DDGI" },
		{ "ModuleRelativePath", "Public/MBGIStaticDDGIAsset.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStructPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetDistanceAtlasSize_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(MBGIStaticDDGIAsset_eventGetDistanceAtlasSize_Parms, ReturnValue), Z_Construct_UScriptStruct_FIntPoint, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetDistanceAtlasSize_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetDistanceAtlasSize_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetDistanceAtlasSize_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetDistanceAtlasSize_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_UMBGIStaticDDGIAsset, nullptr, "GetDistanceAtlasSize", nullptr, nullptr, Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetDistanceAtlasSize_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetDistanceAtlasSize_Statics::PropPointers), sizeof(Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetDistanceAtlasSize_Statics::MBGIStaticDDGIAsset_eventGetDistanceAtlasSize_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54820401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetDistanceAtlasSize_Statics::Function_MetaDataParams), Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetDistanceAtlasSize_Statics::Function_MetaDataParams) };
static_assert(sizeof(Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetDistanceAtlasSize_Statics::MBGIStaticDDGIAsset_eventGetDistanceAtlasSize_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetDistanceAtlasSize()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetDistanceAtlasSize_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UMBGIStaticDDGIAsset::execGetDistanceAtlasSize)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(FIntPoint*)Z_Param__Result=P_THIS->GetDistanceAtlasSize();
	P_NATIVE_END;
}
// End Class UMBGIStaticDDGIAsset Function GetDistanceAtlasSize

// Begin Class UMBGIStaticDDGIAsset Function GetIrradianceAtlasSize
struct Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetIrradianceAtlasSize_Statics
{
	struct MBGIStaticDDGIAsset_eventGetIrradianceAtlasSize_Parms
	{
		FIntPoint ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Static DDGI" },
		{ "ModuleRelativePath", "Public/MBGIStaticDDGIAsset.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStructPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetIrradianceAtlasSize_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(MBGIStaticDDGIAsset_eventGetIrradianceAtlasSize_Parms, ReturnValue), Z_Construct_UScriptStruct_FIntPoint, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetIrradianceAtlasSize_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetIrradianceAtlasSize_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetIrradianceAtlasSize_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetIrradianceAtlasSize_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_UMBGIStaticDDGIAsset, nullptr, "GetIrradianceAtlasSize", nullptr, nullptr, Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetIrradianceAtlasSize_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetIrradianceAtlasSize_Statics::PropPointers), sizeof(Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetIrradianceAtlasSize_Statics::MBGIStaticDDGIAsset_eventGetIrradianceAtlasSize_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54820401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetIrradianceAtlasSize_Statics::Function_MetaDataParams), Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetIrradianceAtlasSize_Statics::Function_MetaDataParams) };
static_assert(sizeof(Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetIrradianceAtlasSize_Statics::MBGIStaticDDGIAsset_eventGetIrradianceAtlasSize_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetIrradianceAtlasSize()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetIrradianceAtlasSize_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UMBGIStaticDDGIAsset::execGetIrradianceAtlasSize)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(FIntPoint*)Z_Param__Result=P_THIS->GetIrradianceAtlasSize();
	P_NATIVE_END;
}
// End Class UMBGIStaticDDGIAsset Function GetIrradianceAtlasSize

// Begin Class UMBGIStaticDDGIAsset Function GetProbeCount
struct Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetProbeCount_Statics
{
	struct MBGIStaticDDGIAsset_eventGetProbeCount_Parms
	{
		int32 ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Static DDGI" },
		{ "ModuleRelativePath", "Public/MBGIStaticDDGIAsset.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FIntPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FIntPropertyParams Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetProbeCount_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(MBGIStaticDDGIAsset_eventGetProbeCount_Parms, ReturnValue), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetProbeCount_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetProbeCount_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetProbeCount_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetProbeCount_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_UMBGIStaticDDGIAsset, nullptr, "GetProbeCount", nullptr, nullptr, Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetProbeCount_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetProbeCount_Statics::PropPointers), sizeof(Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetProbeCount_Statics::MBGIStaticDDGIAsset_eventGetProbeCount_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetProbeCount_Statics::Function_MetaDataParams), Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetProbeCount_Statics::Function_MetaDataParams) };
static_assert(sizeof(Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetProbeCount_Statics::MBGIStaticDDGIAsset_eventGetProbeCount_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetProbeCount()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetProbeCount_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UMBGIStaticDDGIAsset::execGetProbeCount)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(int32*)Z_Param__Result=P_THIS->GetProbeCount();
	P_NATIVE_END;
}
// End Class UMBGIStaticDDGIAsset Function GetProbeCount

// Begin Class UMBGIStaticDDGIAsset Function IsStateIndexValid
struct Z_Construct_UFunction_UMBGIStaticDDGIAsset_IsStateIndexValid_Statics
{
	struct MBGIStaticDDGIAsset_eventIsStateIndexValid_Parms
	{
		int32 Index;
		bool ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Static DDGI" },
		{ "ModuleRelativePath", "Public/MBGIStaticDDGIAsset.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FIntPropertyParams NewProp_Index;
	static void NewProp_ReturnValue_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FIntPropertyParams Z_Construct_UFunction_UMBGIStaticDDGIAsset_IsStateIndexValid_Statics::NewProp_Index = { "Index", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(MBGIStaticDDGIAsset_eventIsStateIndexValid_Parms, Index), METADATA_PARAMS(0, nullptr) };
void Z_Construct_UFunction_UMBGIStaticDDGIAsset_IsStateIndexValid_Statics::NewProp_ReturnValue_SetBit(void* Obj)
{
	((MBGIStaticDDGIAsset_eventIsStateIndexValid_Parms*)Obj)->ReturnValue = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UFunction_UMBGIStaticDDGIAsset_IsStateIndexValid_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(MBGIStaticDDGIAsset_eventIsStateIndexValid_Parms), &Z_Construct_UFunction_UMBGIStaticDDGIAsset_IsStateIndexValid_Statics::NewProp_ReturnValue_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UMBGIStaticDDGIAsset_IsStateIndexValid_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UMBGIStaticDDGIAsset_IsStateIndexValid_Statics::NewProp_Index,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UMBGIStaticDDGIAsset_IsStateIndexValid_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UMBGIStaticDDGIAsset_IsStateIndexValid_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UMBGIStaticDDGIAsset_IsStateIndexValid_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_UMBGIStaticDDGIAsset, nullptr, "IsStateIndexValid", nullptr, nullptr, Z_Construct_UFunction_UMBGIStaticDDGIAsset_IsStateIndexValid_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_UMBGIStaticDDGIAsset_IsStateIndexValid_Statics::PropPointers), sizeof(Z_Construct_UFunction_UMBGIStaticDDGIAsset_IsStateIndexValid_Statics::MBGIStaticDDGIAsset_eventIsStateIndexValid_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UMBGIStaticDDGIAsset_IsStateIndexValid_Statics::Function_MetaDataParams), Z_Construct_UFunction_UMBGIStaticDDGIAsset_IsStateIndexValid_Statics::Function_MetaDataParams) };
static_assert(sizeof(Z_Construct_UFunction_UMBGIStaticDDGIAsset_IsStateIndexValid_Statics::MBGIStaticDDGIAsset_eventIsStateIndexValid_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UMBGIStaticDDGIAsset_IsStateIndexValid()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UMBGIStaticDDGIAsset_IsStateIndexValid_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UMBGIStaticDDGIAsset::execIsStateIndexValid)
{
	P_GET_PROPERTY(FIntProperty,Z_Param_Index);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(bool*)Z_Param__Result=P_THIS->IsStateIndexValid(Z_Param_Index);
	P_NATIVE_END;
}
// End Class UMBGIStaticDDGIAsset Function IsStateIndexValid

// Begin Class UMBGIStaticDDGIAsset Function ValidateAsset
struct Z_Construct_UFunction_UMBGIStaticDDGIAsset_ValidateAsset_Statics
{
	struct MBGIStaticDDGIAsset_eventValidateAsset_Parms
	{
		FText OutMessage;
		bool ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Static DDGI" },
		{ "ModuleRelativePath", "Public/MBGIStaticDDGIAsset.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FTextPropertyParams NewProp_OutMessage;
	static void NewProp_ReturnValue_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FTextPropertyParams Z_Construct_UFunction_UMBGIStaticDDGIAsset_ValidateAsset_Statics::NewProp_OutMessage = { "OutMessage", nullptr, (EPropertyFlags)0x0010000000000180, UECodeGen_Private::EPropertyGenFlags::Text, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(MBGIStaticDDGIAsset_eventValidateAsset_Parms, OutMessage), METADATA_PARAMS(0, nullptr) };
void Z_Construct_UFunction_UMBGIStaticDDGIAsset_ValidateAsset_Statics::NewProp_ReturnValue_SetBit(void* Obj)
{
	((MBGIStaticDDGIAsset_eventValidateAsset_Parms*)Obj)->ReturnValue = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UFunction_UMBGIStaticDDGIAsset_ValidateAsset_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(MBGIStaticDDGIAsset_eventValidateAsset_Parms), &Z_Construct_UFunction_UMBGIStaticDDGIAsset_ValidateAsset_Statics::NewProp_ReturnValue_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UMBGIStaticDDGIAsset_ValidateAsset_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UMBGIStaticDDGIAsset_ValidateAsset_Statics::NewProp_OutMessage,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UMBGIStaticDDGIAsset_ValidateAsset_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UMBGIStaticDDGIAsset_ValidateAsset_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UMBGIStaticDDGIAsset_ValidateAsset_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_UMBGIStaticDDGIAsset, nullptr, "ValidateAsset", nullptr, nullptr, Z_Construct_UFunction_UMBGIStaticDDGIAsset_ValidateAsset_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_UMBGIStaticDDGIAsset_ValidateAsset_Statics::PropPointers), sizeof(Z_Construct_UFunction_UMBGIStaticDDGIAsset_ValidateAsset_Statics::MBGIStaticDDGIAsset_eventValidateAsset_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54420401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UMBGIStaticDDGIAsset_ValidateAsset_Statics::Function_MetaDataParams), Z_Construct_UFunction_UMBGIStaticDDGIAsset_ValidateAsset_Statics::Function_MetaDataParams) };
static_assert(sizeof(Z_Construct_UFunction_UMBGIStaticDDGIAsset_ValidateAsset_Statics::MBGIStaticDDGIAsset_eventValidateAsset_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UMBGIStaticDDGIAsset_ValidateAsset()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UMBGIStaticDDGIAsset_ValidateAsset_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UMBGIStaticDDGIAsset::execValidateAsset)
{
	P_GET_PROPERTY_REF(FTextProperty,Z_Param_Out_OutMessage);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(bool*)Z_Param__Result=P_THIS->ValidateAsset(Z_Param_Out_OutMessage);
	P_NATIVE_END;
}
// End Class UMBGIStaticDDGIAsset Function ValidateAsset

// Begin Class UMBGIStaticDDGIAsset
void UMBGIStaticDDGIAsset::StaticRegisterNativesUMBGIStaticDDGIAsset()
{
	UClass* Class = UMBGIStaticDDGIAsset::StaticClass();
	static const FNameNativePtrPair Funcs[] = {
		{ "GetDistanceAtlasSize", &UMBGIStaticDDGIAsset::execGetDistanceAtlasSize },
		{ "GetIrradianceAtlasSize", &UMBGIStaticDDGIAsset::execGetIrradianceAtlasSize },
		{ "GetProbeCount", &UMBGIStaticDDGIAsset::execGetProbeCount },
		{ "IsStateIndexValid", &UMBGIStaticDDGIAsset::execIsStateIndexValid },
		{ "ValidateAsset", &UMBGIStaticDDGIAsset::execValidateAsset },
	};
	FNativeFunctionRegistrar::RegisterFunctions(Class, Funcs, UE_ARRAY_COUNT(Funcs));
}
IMPLEMENT_CLASS_NO_AUTO_REGISTRATION(UMBGIStaticDDGIAsset);
UClass* Z_Construct_UClass_UMBGIStaticDDGIAsset_NoRegister()
{
	return UMBGIStaticDDGIAsset::StaticClass();
}
struct Z_Construct_UClass_UMBGIStaticDDGIAsset_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
		{ "BlueprintType", "true" },
		{ "IncludePath", "MBGIStaticDDGIAsset.h" },
		{ "ModuleRelativePath", "Public/MBGIStaticDDGIAsset.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ProbeCounts_MetaData[] = {
		{ "Category", "Static DDGI|Layout" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Regular probe grid in local volume space. */" },
#endif
		{ "ModuleRelativePath", "Public/MBGIStaticDDGIAsset.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Regular probe grid in local volume space." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_VolumeLocalExtent_MetaData[] = {
		{ "Category", "Static DDGI|Layout" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Local half extent in centimeters used by the bake and runtime volume mapping. */" },
#endif
		{ "ModuleRelativePath", "Public/MBGIStaticDDGIAsset.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Local half extent in centimeters used by the bake and runtime volume mapping." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ProbeSpacingCm_MetaData[] = {
		{ "Category", "Static DDGI|Layout" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Informational spacing in centimeters. Kept in the asset so changed probe density is explicit. */" },
#endif
		{ "ModuleRelativePath", "Public/MBGIStaticDDGIAsset.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Informational spacing in centimeters. Kept in the asset so changed probe density is explicit." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_MaxTraceDistanceCm_MetaData[] = {
		{ "Category", "Static DDGI|Bake" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Maximum ray distance used for distance moment normalization. */" },
#endif
		{ "ModuleRelativePath", "Public/MBGIStaticDDGIAsset.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Maximum ray distance used for distance moment normalization." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_IrradianceOctSize_MetaData[] = {
		{ "Category", "Static DDGI|Atlas" },
		{ "ClampMax", "32" },
		{ "ClampMin", "4" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Directional irradiance tile size without the 1-pixel border. */" },
#endif
		{ "ModuleRelativePath", "Public/MBGIStaticDDGIAsset.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Directional irradiance tile size without the 1-pixel border." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DistanceOctSize_MetaData[] = {
		{ "Category", "Static DDGI|Atlas" },
		{ "ClampMax", "64" },
		{ "ClampMin", "4" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Directional distance tile size without the 1-pixel border. */" },
#endif
		{ "ModuleRelativePath", "Public/MBGIStaticDDGIAsset.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Directional distance tile size without the 1-pixel border." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_StateAssets_MetaData[] = {
		{ "Category", "Static DDGI|States" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Draggable, standalone baked lighting states. Create UMBGIStateAsset assets (or let a bake create one)\n     *  and drag them here; the volume selects among them by State A / State B index. Order is the index. */" },
#endif
		{ "ModuleRelativePath", "Public/MBGIStaticDDGIAsset.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Draggable, standalone baked lighting states. Create UMBGIStateAsset assets (or let a bake create one)\nand drag them here; the volume selects among them by State A / State B index. Order is the index." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_AssetVersion_MetaData[] = {
		{ "Category", "Static DDGI|Versioning" },
		{ "ModuleRelativePath", "Public/MBGIStaticDDGIAsset.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BakeSettingsHash_MetaData[] = {
		{ "Category", "Static DDGI|Versioning" },
		{ "ModuleRelativePath", "Public/MBGIStaticDDGIAsset.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DataHash_MetaData[] = {
		{ "Category", "Static DDGI|Versioning" },
		{ "ModuleRelativePath", "Public/MBGIStaticDDGIAsset.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_EngineVersion_MetaData[] = {
		{ "Category", "Static DDGI|Versioning" },
		{ "ModuleRelativePath", "Public/MBGIStaticDDGIAsset.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_PluginVersion_MetaData[] = {
		{ "Category", "Static DDGI|Versioning" },
		{ "ModuleRelativePath", "Public/MBGIStaticDDGIAsset.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStructPropertyParams NewProp_ProbeCounts;
	static const UECodeGen_Private::FStructPropertyParams NewProp_VolumeLocalExtent;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ProbeSpacingCm;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_MaxTraceDistanceCm;
	static const UECodeGen_Private::FIntPropertyParams NewProp_IrradianceOctSize;
	static const UECodeGen_Private::FIntPropertyParams NewProp_DistanceOctSize;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_StateAssets_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_StateAssets;
	static const UECodeGen_Private::FIntPropertyParams NewProp_AssetVersion;
	static const UECodeGen_Private::FInt64PropertyParams NewProp_BakeSettingsHash;
	static const UECodeGen_Private::FInt64PropertyParams NewProp_DataHash;
	static const UECodeGen_Private::FStrPropertyParams NewProp_EngineVersion;
	static const UECodeGen_Private::FStrPropertyParams NewProp_PluginVersion;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static UObject* (*const DependentSingletons[])();
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetDistanceAtlasSize, "GetDistanceAtlasSize" }, // 464865022
		{ &Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetIrradianceAtlasSize, "GetIrradianceAtlasSize" }, // 3642530489
		{ &Z_Construct_UFunction_UMBGIStaticDDGIAsset_GetProbeCount, "GetProbeCount" }, // 3123669008
		{ &Z_Construct_UFunction_UMBGIStaticDDGIAsset_IsStateIndexValid, "IsStateIndexValid" }, // 105786459
		{ &Z_Construct_UFunction_UMBGIStaticDDGIAsset_ValidateAsset, "ValidateAsset" }, // 4191997270
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<UMBGIStaticDDGIAsset>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
};
const UECodeGen_Private::FStructPropertyParams Z_Construct_UClass_UMBGIStaticDDGIAsset_Statics::NewProp_ProbeCounts = { "ProbeCounts", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIStaticDDGIAsset, ProbeCounts), Z_Construct_UScriptStruct_FIntVector, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ProbeCounts_MetaData), NewProp_ProbeCounts_MetaData) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UClass_UMBGIStaticDDGIAsset_Statics::NewProp_VolumeLocalExtent = { "VolumeLocalExtent", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIStaticDDGIAsset, VolumeLocalExtent), Z_Construct_UScriptStruct_FVector, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_VolumeLocalExtent_MetaData), NewProp_VolumeLocalExtent_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UMBGIStaticDDGIAsset_Statics::NewProp_ProbeSpacingCm = { "ProbeSpacingCm", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIStaticDDGIAsset, ProbeSpacingCm), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ProbeSpacingCm_MetaData), NewProp_ProbeSpacingCm_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UMBGIStaticDDGIAsset_Statics::NewProp_MaxTraceDistanceCm = { "MaxTraceDistanceCm", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIStaticDDGIAsset, MaxTraceDistanceCm), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_MaxTraceDistanceCm_MetaData), NewProp_MaxTraceDistanceCm_MetaData) };
const UECodeGen_Private::FIntPropertyParams Z_Construct_UClass_UMBGIStaticDDGIAsset_Statics::NewProp_IrradianceOctSize = { "IrradianceOctSize", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIStaticDDGIAsset, IrradianceOctSize), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_IrradianceOctSize_MetaData), NewProp_IrradianceOctSize_MetaData) };
const UECodeGen_Private::FIntPropertyParams Z_Construct_UClass_UMBGIStaticDDGIAsset_Statics::NewProp_DistanceOctSize = { "DistanceOctSize", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIStaticDDGIAsset, DistanceOctSize), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DistanceOctSize_MetaData), NewProp_DistanceOctSize_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_UMBGIStaticDDGIAsset_Statics::NewProp_StateAssets_Inner = { "StateAssets", nullptr, (EPropertyFlags)0x0104000000000000, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, Z_Construct_UClass_UMBGIStateAsset_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FArrayPropertyParams Z_Construct_UClass_UMBGIStaticDDGIAsset_Statics::NewProp_StateAssets = { "StateAssets", nullptr, (EPropertyFlags)0x0114000000000005, UECodeGen_Private::EPropertyGenFlags::Array, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIStaticDDGIAsset, StateAssets), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_StateAssets_MetaData), NewProp_StateAssets_MetaData) };
const UECodeGen_Private::FIntPropertyParams Z_Construct_UClass_UMBGIStaticDDGIAsset_Statics::NewProp_AssetVersion = { "AssetVersion", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIStaticDDGIAsset, AssetVersion), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_AssetVersion_MetaData), NewProp_AssetVersion_MetaData) };
const UECodeGen_Private::FInt64PropertyParams Z_Construct_UClass_UMBGIStaticDDGIAsset_Statics::NewProp_BakeSettingsHash = { "BakeSettingsHash", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Int64, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIStaticDDGIAsset, BakeSettingsHash), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BakeSettingsHash_MetaData), NewProp_BakeSettingsHash_MetaData) };
const UECodeGen_Private::FInt64PropertyParams Z_Construct_UClass_UMBGIStaticDDGIAsset_Statics::NewProp_DataHash = { "DataHash", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Int64, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIStaticDDGIAsset, DataHash), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DataHash_MetaData), NewProp_DataHash_MetaData) };
const UECodeGen_Private::FStrPropertyParams Z_Construct_UClass_UMBGIStaticDDGIAsset_Statics::NewProp_EngineVersion = { "EngineVersion", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIStaticDDGIAsset, EngineVersion), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_EngineVersion_MetaData), NewProp_EngineVersion_MetaData) };
const UECodeGen_Private::FStrPropertyParams Z_Construct_UClass_UMBGIStaticDDGIAsset_Statics::NewProp_PluginVersion = { "PluginVersion", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIStaticDDGIAsset, PluginVersion), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_PluginVersion_MetaData), NewProp_PluginVersion_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UClass_UMBGIStaticDDGIAsset_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIStaticDDGIAsset_Statics::NewProp_ProbeCounts,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIStaticDDGIAsset_Statics::NewProp_VolumeLocalExtent,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIStaticDDGIAsset_Statics::NewProp_ProbeSpacingCm,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIStaticDDGIAsset_Statics::NewProp_MaxTraceDistanceCm,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIStaticDDGIAsset_Statics::NewProp_IrradianceOctSize,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIStaticDDGIAsset_Statics::NewProp_DistanceOctSize,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIStaticDDGIAsset_Statics::NewProp_StateAssets_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIStaticDDGIAsset_Statics::NewProp_StateAssets,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIStaticDDGIAsset_Statics::NewProp_AssetVersion,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIStaticDDGIAsset_Statics::NewProp_BakeSettingsHash,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIStaticDDGIAsset_Statics::NewProp_DataHash,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIStaticDDGIAsset_Statics::NewProp_EngineVersion,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIStaticDDGIAsset_Statics::NewProp_PluginVersion,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_UMBGIStaticDDGIAsset_Statics::PropPointers) < 2048);
UObject* (*const Z_Construct_UClass_UMBGIStaticDDGIAsset_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_UDataAsset,
	(UObject* (*)())Z_Construct_UPackage__Script_MovableBakedGI,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_UMBGIStaticDDGIAsset_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_UMBGIStaticDDGIAsset_Statics::ClassParams = {
	&UMBGIStaticDDGIAsset::StaticClass,
	nullptr,
	&StaticCppClassTypeInfo,
	DependentSingletons,
	FuncInfo,
	Z_Construct_UClass_UMBGIStaticDDGIAsset_Statics::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	UE_ARRAY_COUNT(FuncInfo),
	UE_ARRAY_COUNT(Z_Construct_UClass_UMBGIStaticDDGIAsset_Statics::PropPointers),
	0,
	0x001000A0u,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_UMBGIStaticDDGIAsset_Statics::Class_MetaDataParams), Z_Construct_UClass_UMBGIStaticDDGIAsset_Statics::Class_MetaDataParams)
};
UClass* Z_Construct_UClass_UMBGIStaticDDGIAsset()
{
	if (!Z_Registration_Info_UClass_UMBGIStaticDDGIAsset.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_UMBGIStaticDDGIAsset.OuterSingleton, Z_Construct_UClass_UMBGIStaticDDGIAsset_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_UMBGIStaticDDGIAsset.OuterSingleton;
}
template<> MOVABLEBAKEDGI_API UClass* StaticClass<UMBGIStaticDDGIAsset>()
{
	return UMBGIStaticDDGIAsset::StaticClass();
}
UMBGIStaticDDGIAsset::UMBGIStaticDDGIAsset(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer) {}
DEFINE_VTABLE_PTR_HELPER_CTOR(UMBGIStaticDDGIAsset);
UMBGIStaticDDGIAsset::~UMBGIStaticDDGIAsset() {}
// End Class UMBGIStaticDDGIAsset

// Begin Registration
struct Z_CompiledInDeferFile_FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MBGIStaticDDGIAsset_h_Statics
{
	static constexpr FEnumRegisterCompiledInInfo EnumInfo[] = {
		{ EMBGIAtlasFormat_StaticEnum, TEXT("EMBGIAtlasFormat"), &Z_Registration_Info_UEnum_EMBGIAtlasFormat, CONSTRUCT_RELOAD_VERSION_INFO(FEnumReloadVersionInfo, 503940850U) },
	};
	static constexpr FStructRegisterCompiledInInfo ScriptStructInfo[] = {
		{ FMBGIDDGIState::StaticStruct, Z_Construct_UScriptStruct_FMBGIDDGIState_Statics::NewStructOps, TEXT("MBGIDDGIState"), &Z_Registration_Info_UScriptStruct_MBGIDDGIState, CONSTRUCT_RELOAD_VERSION_INFO(FStructReloadVersionInfo, sizeof(FMBGIDDGIState), 74446328U) },
	};
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_UMBGIStaticDDGIAsset, UMBGIStaticDDGIAsset::StaticClass, TEXT("UMBGIStaticDDGIAsset"), &Z_Registration_Info_UClass_UMBGIStaticDDGIAsset, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(UMBGIStaticDDGIAsset), 4150335937U) },
	};
};
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MBGIStaticDDGIAsset_h_1766433494(TEXT("/Script/MovableBakedGI"),
	Z_CompiledInDeferFile_FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MBGIStaticDDGIAsset_h_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MBGIStaticDDGIAsset_h_Statics::ClassInfo),
	Z_CompiledInDeferFile_FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MBGIStaticDDGIAsset_h_Statics::ScriptStructInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MBGIStaticDDGIAsset_h_Statics::ScriptStructInfo),
	Z_CompiledInDeferFile_FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MBGIStaticDDGIAsset_h_Statics::EnumInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MBGIStaticDDGIAsset_h_Statics::EnumInfo));
// End Registration
PRAGMA_ENABLE_DEPRECATION_WARNINGS
