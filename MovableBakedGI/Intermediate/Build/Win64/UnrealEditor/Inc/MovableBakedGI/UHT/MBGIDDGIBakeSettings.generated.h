// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "MBGIDDGIBakeSettings.h"
#include "UObject/ObjectMacros.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
#ifdef MOVABLEBAKEDGI_MBGIDDGIBakeSettings_generated_h
#error "MBGIDDGIBakeSettings.generated.h already included, missing '#pragma once' in MBGIDDGIBakeSettings.h"
#endif
#define MOVABLEBAKEDGI_MBGIDDGIBakeSettings_generated_h

#define FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MBGIDDGIBakeSettings_h_26_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execComputeSettingsHash);


#define FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MBGIDDGIBakeSettings_h_26_INCLASS_NO_PURE_DECLS \
private: \
	static void StaticRegisterNativesUMBGIDDGIBakeSettings(); \
	friend struct Z_Construct_UClass_UMBGIDDGIBakeSettings_Statics; \
public: \
	DECLARE_CLASS(UMBGIDDGIBakeSettings, UDataAsset, COMPILED_IN_FLAGS(0), CASTCLASS_None, TEXT("/Script/MovableBakedGI"), NO_API) \
	DECLARE_SERIALIZER(UMBGIDDGIBakeSettings)


#define FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MBGIDDGIBakeSettings_h_26_ENHANCED_CONSTRUCTORS \
	/** Standard constructor, called after all reflected properties have been initialized */ \
	NO_API UMBGIDDGIBakeSettings(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()); \
private: \
	/** Private move- and copy-constructors, should never be used */ \
	UMBGIDDGIBakeSettings(UMBGIDDGIBakeSettings&&); \
	UMBGIDDGIBakeSettings(const UMBGIDDGIBakeSettings&); \
public: \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, UMBGIDDGIBakeSettings); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(UMBGIDDGIBakeSettings); \
	DEFINE_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(UMBGIDDGIBakeSettings) \
	NO_API virtual ~UMBGIDDGIBakeSettings();


#define FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MBGIDDGIBakeSettings_h_23_PROLOG
#define FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MBGIDDGIBakeSettings_h_26_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MBGIDDGIBakeSettings_h_26_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MBGIDDGIBakeSettings_h_26_INCLASS_NO_PURE_DECLS \
	FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MBGIDDGIBakeSettings_h_26_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


template<> MOVABLEBAKEDGI_API UClass* StaticClass<class UMBGIDDGIBakeSettings>();

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MBGIDDGIBakeSettings_h


#define FOREACH_ENUM_EMBGIDDGIBAKEBACKEND(op) \
	op(EMBGIDDGIBakeBackend::CpuSceneTrace) \
	op(EMBGIDDGIBakeBackend::EditorDxrRayTracing) \
	op(EMBGIDDGIBakeBackend::EditorProbeCubeCaptureRGBA) \
	op(EMBGIDDGIBakeBackend::GpuSceneCapture) 

enum class EMBGIDDGIBakeBackend : uint8;
template<> struct TIsUEnumClass<EMBGIDDGIBakeBackend> { enum { Value = true }; };
template<> MOVABLEBAKEDGI_API UEnum* StaticEnum<EMBGIDDGIBakeBackend>();

PRAGMA_ENABLE_DEPRECATION_WARNINGS
