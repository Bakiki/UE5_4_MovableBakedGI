// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "MBGIStaticDDGIAsset.h"
#include "UObject/ObjectMacros.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
#ifdef MOVABLEBAKEDGI_MBGIStaticDDGIAsset_generated_h
#error "MBGIStaticDDGIAsset.generated.h already included, missing '#pragma once' in MBGIStaticDDGIAsset.h"
#endif
#define MOVABLEBAKEDGI_MBGIStaticDDGIAsset_generated_h

#define FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MBGIStaticDDGIAsset_h_44_GENERATED_BODY \
	friend struct Z_Construct_UScriptStruct_FMBGIDDGIState_Statics; \
	static class UScriptStruct* StaticStruct();


template<> MOVABLEBAKEDGI_API UScriptStruct* StaticStruct<struct FMBGIDDGIState>();

#define FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MBGIStaticDDGIAsset_h_106_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execValidateAsset); \
	DECLARE_FUNCTION(execGetDistanceAtlasSize); \
	DECLARE_FUNCTION(execGetIrradianceAtlasSize); \
	DECLARE_FUNCTION(execGetProbeCount); \
	DECLARE_FUNCTION(execIsStateIndexValid);


#define FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MBGIStaticDDGIAsset_h_106_INCLASS_NO_PURE_DECLS \
private: \
	static void StaticRegisterNativesUMBGIStaticDDGIAsset(); \
	friend struct Z_Construct_UClass_UMBGIStaticDDGIAsset_Statics; \
public: \
	DECLARE_CLASS(UMBGIStaticDDGIAsset, UDataAsset, COMPILED_IN_FLAGS(0), CASTCLASS_None, TEXT("/Script/MovableBakedGI"), NO_API) \
	DECLARE_SERIALIZER(UMBGIStaticDDGIAsset)


#define FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MBGIStaticDDGIAsset_h_106_ENHANCED_CONSTRUCTORS \
	/** Standard constructor, called after all reflected properties have been initialized */ \
	NO_API UMBGIStaticDDGIAsset(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()); \
private: \
	/** Private move- and copy-constructors, should never be used */ \
	UMBGIStaticDDGIAsset(UMBGIStaticDDGIAsset&&); \
	UMBGIStaticDDGIAsset(const UMBGIStaticDDGIAsset&); \
public: \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, UMBGIStaticDDGIAsset); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(UMBGIStaticDDGIAsset); \
	DEFINE_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(UMBGIStaticDDGIAsset) \
	NO_API virtual ~UMBGIStaticDDGIAsset();


#define FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MBGIStaticDDGIAsset_h_103_PROLOG
#define FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MBGIStaticDDGIAsset_h_106_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MBGIStaticDDGIAsset_h_106_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MBGIStaticDDGIAsset_h_106_INCLASS_NO_PURE_DECLS \
	FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MBGIStaticDDGIAsset_h_106_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


template<> MOVABLEBAKEDGI_API UClass* StaticClass<class UMBGIStaticDDGIAsset>();

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MBGIStaticDDGIAsset_h


#define FOREACH_ENUM_EMBGIATLASFORMAT(op) \
	op(EMBGIAtlasFormat::RGBA16F) \
	op(EMBGIAtlasFormat::BC6H) \
	op(EMBGIAtlasFormat::BC7) 

enum class EMBGIAtlasFormat : uint8;
template<> struct TIsUEnumClass<EMBGIAtlasFormat> { enum { Value = true }; };
template<> MOVABLEBAKEDGI_API UEnum* StaticEnum<EMBGIAtlasFormat>();

PRAGMA_ENABLE_DEPRECATION_WARNINGS
