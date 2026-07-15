// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "MovableBakedGI/Public/MBGIDDGIBakeSettings.h"
PRAGMA_DISABLE_DEPRECATION_WARNINGS
void EmptyLinkFunctionForGeneratedCodeMBGIDDGIBakeSettings() {}

// Begin Cross Module References
COREUOBJECT_API UScriptStruct* Z_Construct_UScriptStruct_FLinearColor();
ENGINE_API UClass* Z_Construct_UClass_UDataAsset();
MOVABLEBAKEDGI_API UClass* Z_Construct_UClass_UMBGIDDGIBakeSettings();
MOVABLEBAKEDGI_API UClass* Z_Construct_UClass_UMBGIDDGIBakeSettings_NoRegister();
MOVABLEBAKEDGI_API UEnum* Z_Construct_UEnum_MovableBakedGI_EMBGIDDGIBakeBackend();
UPackage* Z_Construct_UPackage__Script_MovableBakedGI();
// End Cross Module References

// Begin Enum EMBGIDDGIBakeBackend
static FEnumRegistrationInfo Z_Registration_Info_UEnum_EMBGIDDGIBakeBackend;
static UEnum* EMBGIDDGIBakeBackend_StaticEnum()
{
	if (!Z_Registration_Info_UEnum_EMBGIDDGIBakeBackend.OuterSingleton)
	{
		Z_Registration_Info_UEnum_EMBGIDDGIBakeBackend.OuterSingleton = GetStaticEnum(Z_Construct_UEnum_MovableBakedGI_EMBGIDDGIBakeBackend, (UObject*)Z_Construct_UPackage__Script_MovableBakedGI(), TEXT("EMBGIDDGIBakeBackend"));
	}
	return Z_Registration_Info_UEnum_EMBGIDDGIBakeBackend.OuterSingleton;
}
template<> MOVABLEBAKEDGI_API UEnum* StaticEnum<EMBGIDDGIBakeBackend>()
{
	return EMBGIDDGIBakeBackend_StaticEnum();
}
struct Z_Construct_UEnum_MovableBakedGI_EMBGIDDGIBakeBackend_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Enum_MetaDataParams[] = {
		{ "BlueprintType", "true" },
		{ "CpuSceneTrace.Comment", "/** Reference/editor fallback only. Production target is the validated Editor DXR backend. */" },
		{ "CpuSceneTrace.DisplayName", "CPU Reference Scene Trace" },
		{ "CpuSceneTrace.Name", "EMBGIDDGIBakeBackend::CpuSceneTrace" },
		{ "CpuSceneTrace.ToolTip", "Reference/editor fallback only. Production target is the validated Editor DXR backend." },
		{ "EditorDxrRayTracing.Comment", "/** Phase-A visible target. The backend intentionally fails until the UE 5.4 DXR adapter is implemented against validated API. */" },
		{ "EditorDxrRayTracing.DisplayName", "Editor DXR Ray Tracing (Phase A Adapter Required)" },
		{ "EditorDxrRayTracing.Name", "EMBGIDDGIBakeBackend::EditorDxrRayTracing" },
		{ "EditorDxrRayTracing.ToolTip", "Phase-A visible target. The backend intentionally fails until the UE 5.4 DXR adapter is implemented against validated API." },
		{ "EditorProbeCubeCaptureRGBA.Comment", "/** Editor-only probe cubemap capture. RGB stores HDR scene color, A stores scene depth, then fix33 ray-data update builds DDGI atlases. */" },
		{ "EditorProbeCubeCaptureRGBA.DisplayName", "Editor Raster Probe Cube Capture RGBA" },
		{ "EditorProbeCubeCaptureRGBA.Name", "EMBGIDDGIBakeBackend::EditorProbeCubeCaptureRGBA" },
		{ "EditorProbeCubeCaptureRGBA.ToolTip", "Editor-only probe cubemap capture. RGB stores HDR scene color, A stores scene depth, then fix33 ray-data update builds DDGI atlases." },
		{ "GpuSceneCapture.Comment", "/** Removed from active UI/build path. Kept as enum value only so old assets can deserialize. */" },
		{ "GpuSceneCapture.DisplayName", "Removed Deprecated GPU Scene Capture" },
		{ "GpuSceneCapture.Hidden", "" },
		{ "GpuSceneCapture.Name", "EMBGIDDGIBakeBackend::GpuSceneCapture" },
		{ "GpuSceneCapture.ToolTip", "Removed from active UI/build path. Kept as enum value only so old assets can deserialize." },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
	};
#endif // WITH_METADATA
	static constexpr UECodeGen_Private::FEnumeratorParam Enumerators[] = {
		{ "EMBGIDDGIBakeBackend::CpuSceneTrace", (int64)EMBGIDDGIBakeBackend::CpuSceneTrace },
		{ "EMBGIDDGIBakeBackend::EditorDxrRayTracing", (int64)EMBGIDDGIBakeBackend::EditorDxrRayTracing },
		{ "EMBGIDDGIBakeBackend::EditorProbeCubeCaptureRGBA", (int64)EMBGIDDGIBakeBackend::EditorProbeCubeCaptureRGBA },
		{ "EMBGIDDGIBakeBackend::GpuSceneCapture", (int64)EMBGIDDGIBakeBackend::GpuSceneCapture },
	};
	static const UECodeGen_Private::FEnumParams EnumParams;
};
const UECodeGen_Private::FEnumParams Z_Construct_UEnum_MovableBakedGI_EMBGIDDGIBakeBackend_Statics::EnumParams = {
	(UObject*(*)())Z_Construct_UPackage__Script_MovableBakedGI,
	nullptr,
	"EMBGIDDGIBakeBackend",
	"EMBGIDDGIBakeBackend",
	Z_Construct_UEnum_MovableBakedGI_EMBGIDDGIBakeBackend_Statics::Enumerators,
	RF_Public|RF_Transient|RF_MarkAsNative,
	UE_ARRAY_COUNT(Z_Construct_UEnum_MovableBakedGI_EMBGIDDGIBakeBackend_Statics::Enumerators),
	EEnumFlags::None,
	(uint8)UEnum::ECppForm::EnumClass,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UEnum_MovableBakedGI_EMBGIDDGIBakeBackend_Statics::Enum_MetaDataParams), Z_Construct_UEnum_MovableBakedGI_EMBGIDDGIBakeBackend_Statics::Enum_MetaDataParams)
};
UEnum* Z_Construct_UEnum_MovableBakedGI_EMBGIDDGIBakeBackend()
{
	if (!Z_Registration_Info_UEnum_EMBGIDDGIBakeBackend.InnerSingleton)
	{
		UECodeGen_Private::ConstructUEnum(Z_Registration_Info_UEnum_EMBGIDDGIBakeBackend.InnerSingleton, Z_Construct_UEnum_MovableBakedGI_EMBGIDDGIBakeBackend_Statics::EnumParams);
	}
	return Z_Registration_Info_UEnum_EMBGIDDGIBakeBackend.InnerSingleton;
}
// End Enum EMBGIDDGIBakeBackend

// Begin Class UMBGIDDGIBakeSettings Function ComputeSettingsHash
struct Z_Construct_UFunction_UMBGIDDGIBakeSettings_ComputeSettingsHash_Statics
{
	struct MBGIDDGIBakeSettings_eventComputeSettingsHash_Parms
	{
		int64 ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Static DDGI|Bake" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FInt64PropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FInt64PropertyParams Z_Construct_UFunction_UMBGIDDGIBakeSettings_ComputeSettingsHash_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Int64, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(MBGIDDGIBakeSettings_eventComputeSettingsHash_Parms, ReturnValue), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UMBGIDDGIBakeSettings_ComputeSettingsHash_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UMBGIDDGIBakeSettings_ComputeSettingsHash_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UMBGIDDGIBakeSettings_ComputeSettingsHash_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UMBGIDDGIBakeSettings_ComputeSettingsHash_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_UMBGIDDGIBakeSettings, nullptr, "ComputeSettingsHash", nullptr, nullptr, Z_Construct_UFunction_UMBGIDDGIBakeSettings_ComputeSettingsHash_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_UMBGIDDGIBakeSettings_ComputeSettingsHash_Statics::PropPointers), sizeof(Z_Construct_UFunction_UMBGIDDGIBakeSettings_ComputeSettingsHash_Statics::MBGIDDGIBakeSettings_eventComputeSettingsHash_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UMBGIDDGIBakeSettings_ComputeSettingsHash_Statics::Function_MetaDataParams), Z_Construct_UFunction_UMBGIDDGIBakeSettings_ComputeSettingsHash_Statics::Function_MetaDataParams) };
static_assert(sizeof(Z_Construct_UFunction_UMBGIDDGIBakeSettings_ComputeSettingsHash_Statics::MBGIDDGIBakeSettings_eventComputeSettingsHash_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UMBGIDDGIBakeSettings_ComputeSettingsHash()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UMBGIDDGIBakeSettings_ComputeSettingsHash_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UMBGIDDGIBakeSettings::execComputeSettingsHash)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(int64*)Z_Param__Result=P_THIS->ComputeSettingsHash();
	P_NATIVE_END;
}
// End Class UMBGIDDGIBakeSettings Function ComputeSettingsHash

// Begin Class UMBGIDDGIBakeSettings
void UMBGIDDGIBakeSettings::StaticRegisterNativesUMBGIDDGIBakeSettings()
{
	UClass* Class = UMBGIDDGIBakeSettings::StaticClass();
	static const FNameNativePtrPair Funcs[] = {
		{ "ComputeSettingsHash", &UMBGIDDGIBakeSettings::execComputeSettingsHash },
	};
	FNativeFunctionRegistrar::RegisterFunctions(Class, Funcs, UE_ARRAY_COUNT(Funcs));
}
IMPLEMENT_CLASS_NO_AUTO_REGISTRATION(UMBGIDDGIBakeSettings);
UClass* Z_Construct_UClass_UMBGIDDGIBakeSettings_NoRegister()
{
	return UMBGIDDGIBakeSettings::StaticClass();
}
struct Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
		{ "BlueprintType", "true" },
		{ "IncludePath", "MBGIDDGIBakeSettings.h" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BakeBackend_MetaData[] = {
		{ "Category", "Static DDGI|Bake" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Editor-only bake backend. Phase A defaults to CPU Reference so old/fake DXR and SceneCapture paths are not run by accident. */" },
#endif
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Editor-only bake backend. Phase A defaults to CPU Reference so old/fake DXR and SceneCapture paths are not run by accident." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_RaysPerProbe_MetaData[] = {
		{ "Category", "Static DDGI|Bake" },
		{ "ClampMax", "4096" },
		{ "ClampMin", "8" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** CPU-trace sample budget. Editor DXR uses DxrRaysPerProbe instead. */" },
#endif
		{ "EditCondition", "BakeBackend==EMBGIDDGIBakeBackend::CpuSceneTrace" },
		{ "EditConditionHides", "" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "CPU-trace sample budget. Editor DXR uses DxrRaysPerProbe instead." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BounceCount_MetaData[] = {
		{ "Category", "Static DDGI|Bake" },
		{ "ClampMax", "4" },
		{ "ClampMin", "1" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bParallelCpuBake_MetaData[] = {
		{ "Category", "Static DDGI|Bake|CPU Reference" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Parallelizes the CPU reference bake across probes. Uses deterministic per-texel random streams; disable only when debugging collision/threading issues in custom editor builds. */" },
#endif
		{ "EditCondition", "BakeBackend==EMBGIDDGIBakeBackend::CpuSceneTrace" },
		{ "EditConditionHides", "" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Parallelizes the CPU reference bake across probes. Uses deterministic per-texel random streams; disable only when debugging collision/threading issues in custom editor builds." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ParallelProbeThreshold_MetaData[] = {
		{ "Category", "Static DDGI|Bake|CPU Reference" },
		{ "ClampMax", "4096" },
		{ "ClampMin", "1" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Minimum probe count before CPU bake work is split across worker threads. Small volumes stay serial to avoid task overhead. */" },
#endif
		{ "EditCondition", "BakeBackend==EMBGIDDGIBakeBackend::CpuSceneTrace" },
		{ "EditConditionHides", "" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Minimum probe count before CPU bake work is split across worker threads. Small volumes stay serial to avoid task overhead." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DxrRaysPerProbe_MetaData[] = {
		{ "Category", "Static DDGI|Bake|Editor DXR" },
		{ "ClampMax", "8192" },
		{ "ClampMin", "64" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** DXR ray budget per probe for the production Editor DXR bake path. */" },
#endif
		{ "EditCondition", "BakeBackend==EMBGIDDGIBakeBackend::EditorDxrRayTracing" },
		{ "EditConditionHides", "" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "DXR ray budget per probe for the production Editor DXR bake path." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DxrBounceCount_MetaData[] = {
		{ "Category", "Static DDGI|Bake|Editor DXR" },
		{ "ClampMax", "16" },
		{ "ClampMin", "1" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** DXR bounce count. Each bounce re-traces the probes, feeding the previous pass's baked irradiance back\n     *  as indirect light. Most energy arrives by bounce 3-4; higher just costs bake time (linear per bounce). */" },
#endif
		{ "EditCondition", "BakeBackend==EMBGIDDGIBakeBackend::EditorDxrRayTracing" },
		{ "EditConditionHides", "" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "DXR bounce count. Each bounce re-traces the probes, feeding the previous pass's baked irradiance back\nas indirect light. Most energy arrives by bounce 3-4; higher just costs bake time (linear per bounce)." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bExcludeSkeletalMeshesFromDxrBake_MetaData[] = {
		{ "Category", "Static DDGI|Bake|Editor DXR" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Exclude actors/components containing SkeletalMeshComponents from the Editor DXR bake. */" },
#endif
		{ "EditCondition", "BakeBackend==EMBGIDDGIBakeBackend::EditorDxrRayTracing" },
		{ "EditConditionHides", "" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Exclude actors/components containing SkeletalMeshComponents from the Editor DXR bake." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DxrSunShadowSoftnessDegrees_MetaData[] = {
		{ "Category", "Static DDGI|Bake|Editor DXR|Lighting" },
		{ "ClampMax", "20.0" },
		{ "ClampMin", "0.0" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Editor DXR bounce: sun soft-shadow penumbra in degrees. 0 = razor-sharp shadows, larger = softer. */" },
#endif
		{ "EditCondition", "BakeBackend==EMBGIDDGIBakeBackend::EditorDxrRayTracing" },
		{ "EditConditionHides", "" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Editor DXR bounce: sun soft-shadow penumbra in degrees. 0 = razor-sharp shadows, larger = softer." },
#endif
		{ "UIMax", "8.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DxrAmbientOcclusionDistanceCm_MetaData[] = {
		{ "Category", "Static DDGI|Bake|Editor DXR|Lighting" },
		{ "ClampMin", "1.0" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Editor DXR bounce: ambient-occlusion reach in cm. Larger = deeper enclosed areas go dark; smaller = only local contact darkening. */" },
#endif
		{ "EditCondition", "BakeBackend==EMBGIDDGIBakeBackend::EditorDxrRayTracing" },
		{ "EditConditionHides", "" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Editor DXR bounce: ambient-occlusion reach in cm. Larger = deeper enclosed areas go dark; smaller = only local contact darkening." },
#endif
		{ "UIMax", "5000.0" },
		{ "UIMin", "50.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DxrAmbientOcclusionStrength_MetaData[] = {
		{ "Category", "Static DDGI|Bake|Editor DXR|Lighting" },
		{ "ClampMax", "1.0" },
		{ "ClampMin", "0.0" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Editor DXR bounce: how strongly enclosed areas lose their ambient fill. 0 = no occlusion, 1 = full ambient occlusion. */" },
#endif
		{ "EditCondition", "BakeBackend==EMBGIDDGIBakeBackend::EditorDxrRayTracing" },
		{ "EditConditionHides", "" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Editor DXR bounce: how strongly enclosed areas lose their ambient fill. 0 = no occlusion, 1 = full ambient occlusion." },
#endif
		{ "UIMax", "1.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DxrDiffuseBoost_MetaData[] = {
		{ "Category", "Static DDGI|Bake|Editor DXR|Lighting" },
		{ "ClampMax", "8.0" },
		{ "ClampMin", "1.0" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Editor DXR bounce: multiplier on each material's average albedo used for light propagation (a \"diffuse boost\").\n     *  Real materials are often physically dark (~0.2), which starves a few-bounce solution; boosting the bounce\n     *  albedo restores lively, coloured inter-reflection while keeping surface hue. It only affects how light\n     *  bounces, not the final surface colour. Boosted albedo is clamped below 1.0 so multi-bounce stays stable\n     *  (albedo >= 1 makes energy diverge). 1 = physical, 2-4 = progressively brighter bounce. */" },
#endif
		{ "DisplayName", "Diffuse (Colour) Boost" },
		{ "EditCondition", "BakeBackend==EMBGIDDGIBakeBackend::EditorDxrRayTracing" },
		{ "EditConditionHides", "" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Editor DXR bounce: multiplier on each material's average albedo used for light propagation (a \"diffuse boost\").\nReal materials are often physically dark (~0.2), which starves a few-bounce solution; boosting the bounce\nalbedo restores lively, coloured inter-reflection while keeping surface hue. It only affects how light\nbounces, not the final surface colour. Boosted albedo is clamped below 1.0 so multi-bounce stays stable\n(albedo >= 1 makes energy diverge). 1 = physical, 2-4 = progressively brighter bounce." },
#endif
		{ "UIMax", "5.0" },
		{ "UIMin", "1.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DxrColorSelfEmission_MetaData[] = {
		{ "Category", "Static DDGI|Bake|Editor DXR|Lighting" },
		{ "ClampMax", "1.0" },
		{ "ClampMin", "0.0" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Editor DXR bounce: a tiny per-material self-emission floor, tinted by the material's own base colour.\n     *  It lifts the darkest, light-starved recesses off pure black with the surface's hue (and bounces via\n     *  multi-bounce, so it stays smooth rather than a flat flood). Magnitude is the brightest channel of the\n     *  floor, so 0.05 = a ~5% colour glow regardless of how dark the material is. 0 = off. */" },
#endif
		{ "DisplayName", "Colour Self-Emission (Floor)" },
		{ "EditCondition", "BakeBackend==EMBGIDDGIBakeBackend::EditorDxrRayTracing" },
		{ "EditConditionHides", "" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Editor DXR bounce: a tiny per-material self-emission floor, tinted by the material's own base colour.\nIt lifts the darkest, light-starved recesses off pure black with the surface's hue (and bounces via\nmulti-bounce, so it stays smooth rather than a flat flood). Magnitude is the brightest channel of the\nfloor, so 0.05 = a ~5% colour glow regardless of how dark the material is. 0 = off." },
#endif
		{ "UIMax", "0.25" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bDxrProbeRelocation_MetaData[] = {
		{ "Category", "Static DDGI|Bake|Editor DXR|Probes" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Editor DXR: relocate probes off nearby geometry (and deactivate buried ones) so they distribute around\n     *  the actual surfaces instead of ending up inside walls/columns/ceilings. Phase 4 - work in progress. */" },
#endif
		{ "DisplayName", "Probe Relocation" },
		{ "EditCondition", "BakeBackend==EMBGIDDGIBakeBackend::EditorDxrRayTracing" },
		{ "EditConditionHides", "" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Editor DXR: relocate probes off nearby geometry (and deactivate buried ones) so they distribute around\nthe actual surfaces instead of ending up inside walls/columns/ceilings. Phase 4 - work in progress." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DxrProbeRelocationDistanceCm_MetaData[] = {
		{ "Category", "Static DDGI|Bake|Editor DXR|Probes" },
		{ "ClampMin", "1.0" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Editor DXR: a probe with a surface closer than this is pushed away from it, by at most this distance. */" },
#endif
		{ "DisplayName", "Probe Relocation Distance (cm)" },
		{ "EditCondition", "BakeBackend==EMBGIDDGIBakeBackend::EditorDxrRayTracing && bDxrProbeRelocation" },
		{ "EditConditionHides", "" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Editor DXR: a probe with a surface closer than this is pushed away from it, by at most this distance." },
#endif
		{ "UIMax", "200.0" },
		{ "UIMin", "5.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ProbeCaptureCubeResolution_MetaData[] = {
		{ "Category", "Static DDGI|Bake|Probe Cube Capture" },
		{ "ClampMax", "16" },
		{ "ClampMin", "4" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** SceneCaptureCube face resolution for Editor Probe Cube Capture RGBA. Kept deliberately small because this path bakes many probes and reads six faces per probe. */" },
#endif
		{ "EditCondition", "BakeBackend==EMBGIDDGIBakeBackend::EditorProbeCubeCaptureRGBA" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "SceneCaptureCube face resolution for Editor Probe Cube Capture RGBA. Kept deliberately small because this path bakes many probes and reads six faces per probe." },
#endif
		{ "UIMax", "16" },
		{ "UIMin", "4" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bProbeCaptureUsePathTracing_MetaData[] = {
		{ "Category", "Static DDGI|Bake|Probe Cube Capture" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Enables Path Tracing on the tick-sliced SceneCaptureCube backend. Each sample is captured on a separate editor tick so accumulation has time to converge and D3D12 descriptor heaps can retire between samples. */" },
#endif
		{ "EditCondition", "BakeBackend==EMBGIDDGIBakeBackend::EditorProbeCubeCaptureRGBA" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Enables Path Tracing on the tick-sliced SceneCaptureCube backend. Each sample is captured on a separate editor tick so accumulation has time to converge and D3D12 descriptor heaps can retire between samples." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ProbeCaptureSamplesPerProbe_MetaData[] = {
		{ "Category", "Static DDGI|Bake|Probe Cube Capture" },
		{ "ClampMax", "64" },
		{ "ClampMin", "1" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Path-traced samples per probe. When PathTracing is enabled, exactly one sample/capture is issued per editor tick and readback happens after this count. Raster capture still uses one sample. */" },
#endif
		{ "EditCondition", "BakeBackend==EMBGIDDGIBakeBackend::EditorProbeCubeCaptureRGBA" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Path-traced samples per probe. When PathTracing is enabled, exactly one sample/capture is issued per editor tick and readback happens after this count. Raster capture still uses one sample." },
#endif
		{ "UIMax", "16" },
		{ "UIMin", "1" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bProbeCaptureDisablePostProcessing_MetaData[] = {
		{ "Category", "Static DDGI|Bake|Probe Cube Capture" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Disables post processing for probe capture so eye adaptation/auto exposure does not bake viewer-dependent brightening/darkening into GI. */" },
#endif
		{ "EditCondition", "BakeBackend==EMBGIDDGIBakeBackend::EditorProbeCubeCaptureRGBA" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Disables post processing for probe capture so eye adaptation/auto exposure does not bake viewer-dependent brightening/darkening into GI." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bProbeCaptureExcludeSkeletalMeshes_MetaData[] = {
		{ "Category", "Static DDGI|Bake|Probe Cube Capture" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Exclude SkeletalMeshComponents from the SceneCaptureCube probe bake. */" },
#endif
		{ "EditCondition", "BakeBackend==EMBGIDDGIBakeBackend::EditorProbeCubeCaptureRGBA" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Exclude SkeletalMeshComponents from the SceneCaptureCube probe bake." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bProbeCaptureCorrectViewDepthToRayDistance_MetaData[] = {
		{ "Category", "Static DDGI|Bake|Probe Cube Capture" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Interprets capture alpha as view-depth and converts it to ray-length per cube pixel. Disable only if alpha is already true ray distance. */" },
#endif
		{ "EditCondition", "BakeBackend==EMBGIDDGIBakeBackend::EditorProbeCubeCaptureRGBA" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Interprets capture alpha as view-depth and converts it to ray-length per cube pixel. Disable only if alpha is already true ray distance." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ProbeCaptureMissDepthThresholdCm_MetaData[] = {
		{ "Category", "Static DDGI|Bake|Probe Cube Capture" },
		{ "ClampMin", "1000.0" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Alpha/depth values at or above this threshold are treated as sky/miss rays. Half-float render targets commonly return 65504 for far/no-hit. */" },
#endif
		{ "EditCondition", "BakeBackend==EMBGIDDGIBakeBackend::EditorProbeCubeCaptureRGBA" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Alpha/depth values at or above this threshold are treated as sky/miss rays. Half-float render targets commonly return 65504 for far/no-hit." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ProbeCaptureRadianceScale_MetaData[] = {
		{ "Category", "Static DDGI|Bake|Probe Cube Capture" },
		{ "ClampMin", "0.0" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** RGB capture multiplier. Keep at 1.0 for physically authored scenes; useful only to match existing project exposure conventions. */" },
#endif
		{ "EditCondition", "BakeBackend==EMBGIDDGIBakeBackend::EditorProbeCubeCaptureRGBA" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "RGB capture multiplier. Keep at 1.0 for physically authored scenes; useful only to match existing project exposure conventions." },
#endif
		{ "UIMax", "4.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ProbeCaptureProbesPerEditorTick_MetaData[] = {
		{ "Category", "Static DDGI|Bake|Probe Cube Capture" },
		{ "ClampMax", "16" },
		{ "ClampMin", "1" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Number of probes processed per editor tick for SceneCapture backend. Keep at 1 to avoid D3D12 descriptor heap spikes. */" },
#endif
		{ "EditCondition", "BakeBackend==EMBGIDDGIBakeBackend::EditorProbeCubeCaptureRGBA" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Number of probes processed per editor tick for SceneCapture backend. Keep at 1 to avoid D3D12 descriptor heap spikes." },
#endif
		{ "UIMax", "4" },
		{ "UIMin", "1" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bExportProbeCaptureDebugJPG_MetaData[] = {
		{ "Category", "Static DDGI|Bake|Probe Cube Capture|Debug" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Debug only: export tonemapped 8-bit JPG contact sheets of captured probe cubemaps under Saved/MovableBakedGI/ProbeCaptureDebug. */" },
#endif
		{ "EditCondition", "BakeBackend==EMBGIDDGIBakeBackend::EditorProbeCubeCaptureRGBA" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Debug only: export tonemapped 8-bit JPG contact sheets of captured probe cubemaps under Saved/MovableBakedGI/ProbeCaptureDebug." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ProbeCaptureDebugJPGMaxCount_MetaData[] = {
		{ "Category", "Static DDGI|Bake|Probe Cube Capture|Debug" },
		{ "ClampMax", "1000000" },
		{ "ClampMin", "0" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Maximum number of probe capture JPG previews written per bake. 0 means unlimited/all matching probes. */" },
#endif
		{ "EditCondition", "BakeBackend==EMBGIDDGIBakeBackend::EditorProbeCubeCaptureRGBA && bExportProbeCaptureDebugJPG" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Maximum number of probe capture JPG previews written per bake. 0 means unlimited/all matching probes." },
#endif
		{ "UIMax", "1024" },
		{ "UIMin", "0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ProbeCaptureDebugJPGEveryNthProbe_MetaData[] = {
		{ "Category", "Static DDGI|Bake|Probe Cube Capture|Debug" },
		{ "ClampMax", "1024" },
		{ "ClampMin", "1" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Export every Nth linear probe index until ProbeCaptureDebugJPGMaxCount has been reached. 1 exports every probe. */" },
#endif
		{ "EditCondition", "BakeBackend==EMBGIDDGIBakeBackend::EditorProbeCubeCaptureRGBA && bExportProbeCaptureDebugJPG" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Export every Nth linear probe index until ProbeCaptureDebugJPGMaxCount has been reached. 1 exports every probe." },
#endif
		{ "UIMax", "64" },
		{ "UIMin", "1" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ProbeCaptureDebugJPGExposure_MetaData[] = {
		{ "Category", "Static DDGI|Bake|Probe Cube Capture|Debug" },
		{ "ClampMax", "64.0" },
		{ "ClampMin", "0.01" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Multiplier applied before Reinhard tonemapping for the 8-bit JPG preview only. Does not affect baked DDGI data. */" },
#endif
		{ "EditCondition", "BakeBackend==EMBGIDDGIBakeBackend::EditorProbeCubeCaptureRGBA && bExportProbeCaptureDebugJPG" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Multiplier applied before Reinhard tonemapping for the 8-bit JPG preview only. Does not affect baked DDGI data." },
#endif
		{ "UIMax", "8.0" },
		{ "UIMin", "0.1" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_IrradianceAngularFilterPasses_MetaData[] = {
		{ "Category", "Static DDGI|Bake|Advanced" },
		{ "ClampMax", "4" },
		{ "ClampMin", "0" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Probe-space angular prefilter. This is not a screen blur; it stabilizes the octahedral irradiance representation and removes star-shaped direction quantization artifacts. */" },
#endif
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Probe-space angular prefilter. This is not a screen blur; it stabilizes the octahedral irradiance representation and removes star-shaped direction quantization artifacts." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_IrradianceAngularFilterStrength_MetaData[] = {
		{ "Category", "Static DDGI|Bake|Advanced" },
		{ "ClampMax", "1.0" },
		{ "ClampMin", "0.0" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
		{ "UIMax", "1.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_IrradianceClamp_MetaData[] = {
		{ "Category", "Static DDGI|Bake|Advanced" },
		{ "ClampMin", "1.0" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
		{ "UIMax", "128.0" },
		{ "UIMin", "1.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_FireflyLuminanceClamp_MetaData[] = {
		{ "Category", "Static DDGI|Bake|Validation" },
		{ "ClampMin", "0.0" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Per-ray luminance clamp before irradiance integration. This is bake-time firefly rejection, not a screen-space blur or runtime hack. */" },
#endif
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Per-ray luminance clamp before irradiance integration. This is bake-time firefly rejection, not a screen-space blur or runtime hack." },
#endif
		{ "UIMax", "128.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bValidateBakeOutput_MetaData[] = {
		{ "Category", "Static DDGI|Bake|Validation" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Reject the bake if the generated atlas contains NaN/Inf or invalid negative distance moments. */" },
#endif
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Reject the bake if the generated atlas contains NaN/Inf or invalid negative distance moments." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bLogBakeStats_MetaData[] = {
		{ "Category", "Static DDGI|Bake|Validation" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Write one concise stats line to the Output Log after a successful bake. */" },
#endif
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Write one concise stats line to the Output Log after a successful bake." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bWriteBakeStatsJson_MetaData[] = {
		{ "Category", "Static DDGI|Bake|Validation" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Optional: write Saved/MovableBakedGI/<Asset>_State_##_BakeStats.json after successful bakes. */" },
#endif
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Optional: write Saved/MovableBakedGI/<Asset>_State_##_BakeStats.json after successful bakes." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_RandomSeed_MetaData[] = {
		{ "Category", "Static DDGI|Bake" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_MaxTraceDistanceCm_MetaData[] = {
		{ "Category", "Static DDGI|Bake" },
		{ "ClampMin", "100.0" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bCompressAtlases_MetaData[] = {
		{ "Category", "Static DDGI|Bake|Compression" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Compress the baked probe atlases to GPU block formats (irradiance -> BC6H, distance -> BC7) to cut asset\n     *  file size and VRAM ~8x. Opt-in: re-bake to apply, and the runtime auto-detects the stored format. The\n     *  distance atlas is precision-sensitive - if you see light leaks at probe boundaries with this on, turn it\n     *  off and re-bake. Backend-agnostic (applies to whatever atlas the bake produced). */" },
#endif
		{ "DisplayName", "Compress Atlases (BC6H / BC7)" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Compress the baked probe atlases to GPU block formats (irradiance -> BC6H, distance -> BC7) to cut asset\nfile size and VRAM ~8x. Opt-in: re-bake to apply, and the runtime auto-detects the stored format. The\ndistance atlas is precision-sensitive - if you see light leaks at probe boundaries with this on, turn it\noff and re-bake. Backend-agnostic (applies to whatever atlas the bake produced)." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_SkyColor_MetaData[] = {
		{ "Category", "Static DDGI|Bake|CPU Reference" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Analytic environment/lighting model for the CPU Reference bake only. The Editor DXR path does not\n// read these (it uses internal scaffolding defaults now, and real scene SkyLight + material albedo\n// later), so they are hidden from the UI unless the CPU Reference backend is selected.\n" },
#endif
		{ "EditCondition", "BakeBackend==EMBGIDDGIBakeBackend::CpuSceneTrace" },
		{ "EditConditionHides", "" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Analytic environment/lighting model for the CPU Reference bake only. The Editor DXR path does not\nread these (it uses internal scaffolding defaults now, and real scene SkyLight + material albedo\nlater), so they are hidden from the UI unless the CPU Reference backend is selected." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_GroundColor_MetaData[] = {
		{ "Category", "Static DDGI|Bake|CPU Reference" },
		{ "EditCondition", "BakeBackend==EMBGIDDGIBakeBackend::CpuSceneTrace" },
		{ "EditConditionHides", "" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_EnvironmentIntensity_MetaData[] = {
		{ "Category", "Static DDGI|Bake|CPU Reference" },
		{ "ClampMin", "0.0" },
		{ "EditCondition", "BakeBackend==EMBGIDDGIBakeBackend::CpuSceneTrace" },
		{ "EditConditionHides", "" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
		{ "UIMax", "4.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_FallbackAlbedo_MetaData[] = {
		{ "Category", "Static DDGI|Bake|CPU Reference" },
		{ "EditCondition", "BakeBackend==EMBGIDDGIBakeBackend::CpuSceneTrace" },
		{ "EditConditionHides", "" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DirectLightIntensityScale_MetaData[] = {
		{ "Category", "Static DDGI|Bake|CPU Reference" },
		{ "ClampMin", "0.0" },
		{ "EditCondition", "BakeBackend==EMBGIDDGIBakeBackend::CpuSceneTrace" },
		{ "EditConditionHides", "" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
		{ "UIMax", "8.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bUseDirectionalLights_MetaData[] = {
		{ "Category", "Static DDGI|Bake|CPU Reference" },
		{ "EditCondition", "BakeBackend==EMBGIDDGIBakeBackend::CpuSceneTrace" },
		{ "EditConditionHides", "" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bTraceDirectionalLightShadows_MetaData[] = {
		{ "Category", "Static DDGI|Bake|CPU Reference" },
		{ "EditCondition", "BakeBackend==EMBGIDDGIBakeBackend::CpuSceneTrace" },
		{ "EditConditionHides", "" },
		{ "ModuleRelativePath", "Public/MBGIDDGIBakeSettings.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FBytePropertyParams NewProp_BakeBackend_Underlying;
	static const UECodeGen_Private::FEnumPropertyParams NewProp_BakeBackend;
	static const UECodeGen_Private::FIntPropertyParams NewProp_RaysPerProbe;
	static const UECodeGen_Private::FIntPropertyParams NewProp_BounceCount;
	static void NewProp_bParallelCpuBake_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bParallelCpuBake;
	static const UECodeGen_Private::FIntPropertyParams NewProp_ParallelProbeThreshold;
	static const UECodeGen_Private::FIntPropertyParams NewProp_DxrRaysPerProbe;
	static const UECodeGen_Private::FIntPropertyParams NewProp_DxrBounceCount;
	static void NewProp_bExcludeSkeletalMeshesFromDxrBake_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bExcludeSkeletalMeshesFromDxrBake;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_DxrSunShadowSoftnessDegrees;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_DxrAmbientOcclusionDistanceCm;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_DxrAmbientOcclusionStrength;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_DxrDiffuseBoost;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_DxrColorSelfEmission;
	static void NewProp_bDxrProbeRelocation_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bDxrProbeRelocation;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_DxrProbeRelocationDistanceCm;
	static const UECodeGen_Private::FIntPropertyParams NewProp_ProbeCaptureCubeResolution;
	static void NewProp_bProbeCaptureUsePathTracing_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bProbeCaptureUsePathTracing;
	static const UECodeGen_Private::FIntPropertyParams NewProp_ProbeCaptureSamplesPerProbe;
	static void NewProp_bProbeCaptureDisablePostProcessing_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bProbeCaptureDisablePostProcessing;
	static void NewProp_bProbeCaptureExcludeSkeletalMeshes_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bProbeCaptureExcludeSkeletalMeshes;
	static void NewProp_bProbeCaptureCorrectViewDepthToRayDistance_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bProbeCaptureCorrectViewDepthToRayDistance;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ProbeCaptureMissDepthThresholdCm;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ProbeCaptureRadianceScale;
	static const UECodeGen_Private::FIntPropertyParams NewProp_ProbeCaptureProbesPerEditorTick;
	static void NewProp_bExportProbeCaptureDebugJPG_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bExportProbeCaptureDebugJPG;
	static const UECodeGen_Private::FIntPropertyParams NewProp_ProbeCaptureDebugJPGMaxCount;
	static const UECodeGen_Private::FIntPropertyParams NewProp_ProbeCaptureDebugJPGEveryNthProbe;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ProbeCaptureDebugJPGExposure;
	static const UECodeGen_Private::FIntPropertyParams NewProp_IrradianceAngularFilterPasses;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_IrradianceAngularFilterStrength;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_IrradianceClamp;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_FireflyLuminanceClamp;
	static void NewProp_bValidateBakeOutput_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bValidateBakeOutput;
	static void NewProp_bLogBakeStats_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bLogBakeStats;
	static void NewProp_bWriteBakeStatsJson_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bWriteBakeStatsJson;
	static const UECodeGen_Private::FIntPropertyParams NewProp_RandomSeed;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_MaxTraceDistanceCm;
	static void NewProp_bCompressAtlases_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bCompressAtlases;
	static const UECodeGen_Private::FStructPropertyParams NewProp_SkyColor;
	static const UECodeGen_Private::FStructPropertyParams NewProp_GroundColor;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_EnvironmentIntensity;
	static const UECodeGen_Private::FStructPropertyParams NewProp_FallbackAlbedo;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_DirectLightIntensityScale;
	static void NewProp_bUseDirectionalLights_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bUseDirectionalLights;
	static void NewProp_bTraceDirectionalLightShadows_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bTraceDirectionalLightShadows;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static UObject* (*const DependentSingletons[])();
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_UMBGIDDGIBakeSettings_ComputeSettingsHash, "ComputeSettingsHash" }, // 3860282176
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<UMBGIDDGIBakeSettings>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
};
const UECodeGen_Private::FBytePropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_BakeBackend_Underlying = { "UnderlyingType", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Byte, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, nullptr, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FEnumPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_BakeBackend = { "BakeBackend", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Enum, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIDDGIBakeSettings, BakeBackend), Z_Construct_UEnum_MovableBakedGI_EMBGIDDGIBakeBackend, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BakeBackend_MetaData), NewProp_BakeBackend_MetaData) }; // 2246595193
const UECodeGen_Private::FIntPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_RaysPerProbe = { "RaysPerProbe", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIDDGIBakeSettings, RaysPerProbe), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_RaysPerProbe_MetaData), NewProp_RaysPerProbe_MetaData) };
const UECodeGen_Private::FIntPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_BounceCount = { "BounceCount", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIDDGIBakeSettings, BounceCount), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BounceCount_MetaData), NewProp_BounceCount_MetaData) };
void Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bParallelCpuBake_SetBit(void* Obj)
{
	((UMBGIDDGIBakeSettings*)Obj)->bParallelCpuBake = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bParallelCpuBake = { "bParallelCpuBake", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(UMBGIDDGIBakeSettings), &Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bParallelCpuBake_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bParallelCpuBake_MetaData), NewProp_bParallelCpuBake_MetaData) };
const UECodeGen_Private::FIntPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_ParallelProbeThreshold = { "ParallelProbeThreshold", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIDDGIBakeSettings, ParallelProbeThreshold), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ParallelProbeThreshold_MetaData), NewProp_ParallelProbeThreshold_MetaData) };
const UECodeGen_Private::FIntPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_DxrRaysPerProbe = { "DxrRaysPerProbe", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIDDGIBakeSettings, DxrRaysPerProbe), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DxrRaysPerProbe_MetaData), NewProp_DxrRaysPerProbe_MetaData) };
const UECodeGen_Private::FIntPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_DxrBounceCount = { "DxrBounceCount", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIDDGIBakeSettings, DxrBounceCount), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DxrBounceCount_MetaData), NewProp_DxrBounceCount_MetaData) };
void Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bExcludeSkeletalMeshesFromDxrBake_SetBit(void* Obj)
{
	((UMBGIDDGIBakeSettings*)Obj)->bExcludeSkeletalMeshesFromDxrBake = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bExcludeSkeletalMeshesFromDxrBake = { "bExcludeSkeletalMeshesFromDxrBake", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(UMBGIDDGIBakeSettings), &Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bExcludeSkeletalMeshesFromDxrBake_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bExcludeSkeletalMeshesFromDxrBake_MetaData), NewProp_bExcludeSkeletalMeshesFromDxrBake_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_DxrSunShadowSoftnessDegrees = { "DxrSunShadowSoftnessDegrees", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIDDGIBakeSettings, DxrSunShadowSoftnessDegrees), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DxrSunShadowSoftnessDegrees_MetaData), NewProp_DxrSunShadowSoftnessDegrees_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_DxrAmbientOcclusionDistanceCm = { "DxrAmbientOcclusionDistanceCm", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIDDGIBakeSettings, DxrAmbientOcclusionDistanceCm), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DxrAmbientOcclusionDistanceCm_MetaData), NewProp_DxrAmbientOcclusionDistanceCm_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_DxrAmbientOcclusionStrength = { "DxrAmbientOcclusionStrength", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIDDGIBakeSettings, DxrAmbientOcclusionStrength), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DxrAmbientOcclusionStrength_MetaData), NewProp_DxrAmbientOcclusionStrength_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_DxrDiffuseBoost = { "DxrDiffuseBoost", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIDDGIBakeSettings, DxrDiffuseBoost), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DxrDiffuseBoost_MetaData), NewProp_DxrDiffuseBoost_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_DxrColorSelfEmission = { "DxrColorSelfEmission", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIDDGIBakeSettings, DxrColorSelfEmission), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DxrColorSelfEmission_MetaData), NewProp_DxrColorSelfEmission_MetaData) };
void Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bDxrProbeRelocation_SetBit(void* Obj)
{
	((UMBGIDDGIBakeSettings*)Obj)->bDxrProbeRelocation = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bDxrProbeRelocation = { "bDxrProbeRelocation", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(UMBGIDDGIBakeSettings), &Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bDxrProbeRelocation_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bDxrProbeRelocation_MetaData), NewProp_bDxrProbeRelocation_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_DxrProbeRelocationDistanceCm = { "DxrProbeRelocationDistanceCm", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIDDGIBakeSettings, DxrProbeRelocationDistanceCm), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DxrProbeRelocationDistanceCm_MetaData), NewProp_DxrProbeRelocationDistanceCm_MetaData) };
const UECodeGen_Private::FIntPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_ProbeCaptureCubeResolution = { "ProbeCaptureCubeResolution", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIDDGIBakeSettings, ProbeCaptureCubeResolution), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ProbeCaptureCubeResolution_MetaData), NewProp_ProbeCaptureCubeResolution_MetaData) };
void Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bProbeCaptureUsePathTracing_SetBit(void* Obj)
{
	((UMBGIDDGIBakeSettings*)Obj)->bProbeCaptureUsePathTracing = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bProbeCaptureUsePathTracing = { "bProbeCaptureUsePathTracing", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(UMBGIDDGIBakeSettings), &Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bProbeCaptureUsePathTracing_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bProbeCaptureUsePathTracing_MetaData), NewProp_bProbeCaptureUsePathTracing_MetaData) };
const UECodeGen_Private::FIntPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_ProbeCaptureSamplesPerProbe = { "ProbeCaptureSamplesPerProbe", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIDDGIBakeSettings, ProbeCaptureSamplesPerProbe), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ProbeCaptureSamplesPerProbe_MetaData), NewProp_ProbeCaptureSamplesPerProbe_MetaData) };
void Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bProbeCaptureDisablePostProcessing_SetBit(void* Obj)
{
	((UMBGIDDGIBakeSettings*)Obj)->bProbeCaptureDisablePostProcessing = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bProbeCaptureDisablePostProcessing = { "bProbeCaptureDisablePostProcessing", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(UMBGIDDGIBakeSettings), &Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bProbeCaptureDisablePostProcessing_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bProbeCaptureDisablePostProcessing_MetaData), NewProp_bProbeCaptureDisablePostProcessing_MetaData) };
void Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bProbeCaptureExcludeSkeletalMeshes_SetBit(void* Obj)
{
	((UMBGIDDGIBakeSettings*)Obj)->bProbeCaptureExcludeSkeletalMeshes = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bProbeCaptureExcludeSkeletalMeshes = { "bProbeCaptureExcludeSkeletalMeshes", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(UMBGIDDGIBakeSettings), &Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bProbeCaptureExcludeSkeletalMeshes_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bProbeCaptureExcludeSkeletalMeshes_MetaData), NewProp_bProbeCaptureExcludeSkeletalMeshes_MetaData) };
void Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bProbeCaptureCorrectViewDepthToRayDistance_SetBit(void* Obj)
{
	((UMBGIDDGIBakeSettings*)Obj)->bProbeCaptureCorrectViewDepthToRayDistance = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bProbeCaptureCorrectViewDepthToRayDistance = { "bProbeCaptureCorrectViewDepthToRayDistance", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(UMBGIDDGIBakeSettings), &Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bProbeCaptureCorrectViewDepthToRayDistance_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bProbeCaptureCorrectViewDepthToRayDistance_MetaData), NewProp_bProbeCaptureCorrectViewDepthToRayDistance_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_ProbeCaptureMissDepthThresholdCm = { "ProbeCaptureMissDepthThresholdCm", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIDDGIBakeSettings, ProbeCaptureMissDepthThresholdCm), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ProbeCaptureMissDepthThresholdCm_MetaData), NewProp_ProbeCaptureMissDepthThresholdCm_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_ProbeCaptureRadianceScale = { "ProbeCaptureRadianceScale", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIDDGIBakeSettings, ProbeCaptureRadianceScale), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ProbeCaptureRadianceScale_MetaData), NewProp_ProbeCaptureRadianceScale_MetaData) };
const UECodeGen_Private::FIntPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_ProbeCaptureProbesPerEditorTick = { "ProbeCaptureProbesPerEditorTick", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIDDGIBakeSettings, ProbeCaptureProbesPerEditorTick), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ProbeCaptureProbesPerEditorTick_MetaData), NewProp_ProbeCaptureProbesPerEditorTick_MetaData) };
void Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bExportProbeCaptureDebugJPG_SetBit(void* Obj)
{
	((UMBGIDDGIBakeSettings*)Obj)->bExportProbeCaptureDebugJPG = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bExportProbeCaptureDebugJPG = { "bExportProbeCaptureDebugJPG", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(UMBGIDDGIBakeSettings), &Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bExportProbeCaptureDebugJPG_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bExportProbeCaptureDebugJPG_MetaData), NewProp_bExportProbeCaptureDebugJPG_MetaData) };
const UECodeGen_Private::FIntPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_ProbeCaptureDebugJPGMaxCount = { "ProbeCaptureDebugJPGMaxCount", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIDDGIBakeSettings, ProbeCaptureDebugJPGMaxCount), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ProbeCaptureDebugJPGMaxCount_MetaData), NewProp_ProbeCaptureDebugJPGMaxCount_MetaData) };
const UECodeGen_Private::FIntPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_ProbeCaptureDebugJPGEveryNthProbe = { "ProbeCaptureDebugJPGEveryNthProbe", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIDDGIBakeSettings, ProbeCaptureDebugJPGEveryNthProbe), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ProbeCaptureDebugJPGEveryNthProbe_MetaData), NewProp_ProbeCaptureDebugJPGEveryNthProbe_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_ProbeCaptureDebugJPGExposure = { "ProbeCaptureDebugJPGExposure", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIDDGIBakeSettings, ProbeCaptureDebugJPGExposure), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ProbeCaptureDebugJPGExposure_MetaData), NewProp_ProbeCaptureDebugJPGExposure_MetaData) };
const UECodeGen_Private::FIntPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_IrradianceAngularFilterPasses = { "IrradianceAngularFilterPasses", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIDDGIBakeSettings, IrradianceAngularFilterPasses), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_IrradianceAngularFilterPasses_MetaData), NewProp_IrradianceAngularFilterPasses_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_IrradianceAngularFilterStrength = { "IrradianceAngularFilterStrength", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIDDGIBakeSettings, IrradianceAngularFilterStrength), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_IrradianceAngularFilterStrength_MetaData), NewProp_IrradianceAngularFilterStrength_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_IrradianceClamp = { "IrradianceClamp", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIDDGIBakeSettings, IrradianceClamp), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_IrradianceClamp_MetaData), NewProp_IrradianceClamp_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_FireflyLuminanceClamp = { "FireflyLuminanceClamp", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIDDGIBakeSettings, FireflyLuminanceClamp), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_FireflyLuminanceClamp_MetaData), NewProp_FireflyLuminanceClamp_MetaData) };
void Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bValidateBakeOutput_SetBit(void* Obj)
{
	((UMBGIDDGIBakeSettings*)Obj)->bValidateBakeOutput = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bValidateBakeOutput = { "bValidateBakeOutput", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(UMBGIDDGIBakeSettings), &Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bValidateBakeOutput_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bValidateBakeOutput_MetaData), NewProp_bValidateBakeOutput_MetaData) };
void Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bLogBakeStats_SetBit(void* Obj)
{
	((UMBGIDDGIBakeSettings*)Obj)->bLogBakeStats = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bLogBakeStats = { "bLogBakeStats", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(UMBGIDDGIBakeSettings), &Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bLogBakeStats_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bLogBakeStats_MetaData), NewProp_bLogBakeStats_MetaData) };
void Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bWriteBakeStatsJson_SetBit(void* Obj)
{
	((UMBGIDDGIBakeSettings*)Obj)->bWriteBakeStatsJson = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bWriteBakeStatsJson = { "bWriteBakeStatsJson", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(UMBGIDDGIBakeSettings), &Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bWriteBakeStatsJson_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bWriteBakeStatsJson_MetaData), NewProp_bWriteBakeStatsJson_MetaData) };
const UECodeGen_Private::FIntPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_RandomSeed = { "RandomSeed", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIDDGIBakeSettings, RandomSeed), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_RandomSeed_MetaData), NewProp_RandomSeed_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_MaxTraceDistanceCm = { "MaxTraceDistanceCm", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIDDGIBakeSettings, MaxTraceDistanceCm), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_MaxTraceDistanceCm_MetaData), NewProp_MaxTraceDistanceCm_MetaData) };
void Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bCompressAtlases_SetBit(void* Obj)
{
	((UMBGIDDGIBakeSettings*)Obj)->bCompressAtlases = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bCompressAtlases = { "bCompressAtlases", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(UMBGIDDGIBakeSettings), &Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bCompressAtlases_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bCompressAtlases_MetaData), NewProp_bCompressAtlases_MetaData) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_SkyColor = { "SkyColor", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIDDGIBakeSettings, SkyColor), Z_Construct_UScriptStruct_FLinearColor, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_SkyColor_MetaData), NewProp_SkyColor_MetaData) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_GroundColor = { "GroundColor", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIDDGIBakeSettings, GroundColor), Z_Construct_UScriptStruct_FLinearColor, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_GroundColor_MetaData), NewProp_GroundColor_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_EnvironmentIntensity = { "EnvironmentIntensity", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIDDGIBakeSettings, EnvironmentIntensity), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_EnvironmentIntensity_MetaData), NewProp_EnvironmentIntensity_MetaData) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_FallbackAlbedo = { "FallbackAlbedo", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIDDGIBakeSettings, FallbackAlbedo), Z_Construct_UScriptStruct_FLinearColor, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_FallbackAlbedo_MetaData), NewProp_FallbackAlbedo_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_DirectLightIntensityScale = { "DirectLightIntensityScale", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UMBGIDDGIBakeSettings, DirectLightIntensityScale), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DirectLightIntensityScale_MetaData), NewProp_DirectLightIntensityScale_MetaData) };
void Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bUseDirectionalLights_SetBit(void* Obj)
{
	((UMBGIDDGIBakeSettings*)Obj)->bUseDirectionalLights = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bUseDirectionalLights = { "bUseDirectionalLights", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(UMBGIDDGIBakeSettings), &Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bUseDirectionalLights_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bUseDirectionalLights_MetaData), NewProp_bUseDirectionalLights_MetaData) };
void Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bTraceDirectionalLightShadows_SetBit(void* Obj)
{
	((UMBGIDDGIBakeSettings*)Obj)->bTraceDirectionalLightShadows = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bTraceDirectionalLightShadows = { "bTraceDirectionalLightShadows", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(UMBGIDDGIBakeSettings), &Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bTraceDirectionalLightShadows_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bTraceDirectionalLightShadows_MetaData), NewProp_bTraceDirectionalLightShadows_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_BakeBackend_Underlying,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_BakeBackend,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_RaysPerProbe,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_BounceCount,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bParallelCpuBake,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_ParallelProbeThreshold,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_DxrRaysPerProbe,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_DxrBounceCount,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bExcludeSkeletalMeshesFromDxrBake,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_DxrSunShadowSoftnessDegrees,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_DxrAmbientOcclusionDistanceCm,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_DxrAmbientOcclusionStrength,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_DxrDiffuseBoost,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_DxrColorSelfEmission,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bDxrProbeRelocation,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_DxrProbeRelocationDistanceCm,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_ProbeCaptureCubeResolution,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bProbeCaptureUsePathTracing,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_ProbeCaptureSamplesPerProbe,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bProbeCaptureDisablePostProcessing,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bProbeCaptureExcludeSkeletalMeshes,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bProbeCaptureCorrectViewDepthToRayDistance,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_ProbeCaptureMissDepthThresholdCm,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_ProbeCaptureRadianceScale,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_ProbeCaptureProbesPerEditorTick,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bExportProbeCaptureDebugJPG,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_ProbeCaptureDebugJPGMaxCount,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_ProbeCaptureDebugJPGEveryNthProbe,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_ProbeCaptureDebugJPGExposure,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_IrradianceAngularFilterPasses,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_IrradianceAngularFilterStrength,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_IrradianceClamp,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_FireflyLuminanceClamp,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bValidateBakeOutput,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bLogBakeStats,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bWriteBakeStatsJson,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_RandomSeed,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_MaxTraceDistanceCm,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bCompressAtlases,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_SkyColor,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_GroundColor,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_EnvironmentIntensity,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_FallbackAlbedo,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_DirectLightIntensityScale,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bUseDirectionalLights,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::NewProp_bTraceDirectionalLightShadows,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::PropPointers) < 2048);
UObject* (*const Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_UDataAsset,
	(UObject* (*)())Z_Construct_UPackage__Script_MovableBakedGI,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::ClassParams = {
	&UMBGIDDGIBakeSettings::StaticClass,
	nullptr,
	&StaticCppClassTypeInfo,
	DependentSingletons,
	FuncInfo,
	Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	UE_ARRAY_COUNT(FuncInfo),
	UE_ARRAY_COUNT(Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::PropPointers),
	0,
	0x001000A0u,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::Class_MetaDataParams), Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::Class_MetaDataParams)
};
UClass* Z_Construct_UClass_UMBGIDDGIBakeSettings()
{
	if (!Z_Registration_Info_UClass_UMBGIDDGIBakeSettings.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_UMBGIDDGIBakeSettings.OuterSingleton, Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_UMBGIDDGIBakeSettings.OuterSingleton;
}
template<> MOVABLEBAKEDGI_API UClass* StaticClass<UMBGIDDGIBakeSettings>()
{
	return UMBGIDDGIBakeSettings::StaticClass();
}
UMBGIDDGIBakeSettings::UMBGIDDGIBakeSettings(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer) {}
DEFINE_VTABLE_PTR_HELPER_CTOR(UMBGIDDGIBakeSettings);
UMBGIDDGIBakeSettings::~UMBGIDDGIBakeSettings() {}
// End Class UMBGIDDGIBakeSettings

// Begin Registration
struct Z_CompiledInDeferFile_FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MBGIDDGIBakeSettings_h_Statics
{
	static constexpr FEnumRegisterCompiledInInfo EnumInfo[] = {
		{ EMBGIDDGIBakeBackend_StaticEnum, TEXT("EMBGIDDGIBakeBackend"), &Z_Registration_Info_UEnum_EMBGIDDGIBakeBackend, CONSTRUCT_RELOAD_VERSION_INFO(FEnumReloadVersionInfo, 2246595193U) },
	};
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_UMBGIDDGIBakeSettings, UMBGIDDGIBakeSettings::StaticClass, TEXT("UMBGIDDGIBakeSettings"), &Z_Registration_Info_UClass_UMBGIDDGIBakeSettings, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(UMBGIDDGIBakeSettings), 333565197U) },
	};
};
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MBGIDDGIBakeSettings_h_42295799(TEXT("/Script/MovableBakedGI"),
	Z_CompiledInDeferFile_FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MBGIDDGIBakeSettings_h_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MBGIDDGIBakeSettings_h_Statics::ClassInfo),
	nullptr, 0,
	Z_CompiledInDeferFile_FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MBGIDDGIBakeSettings_h_Statics::EnumInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MBGIDDGIBakeSettings_h_Statics::EnumInfo));
// End Registration
PRAGMA_ENABLE_DEPRECATION_WARNINGS
