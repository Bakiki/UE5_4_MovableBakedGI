// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "MovableBakedGIFunctionLibrary.h"
#include "UObject/ObjectMacros.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
class UObject;
#ifdef MOVABLEBAKEDGI_MovableBakedGIFunctionLibrary_generated_h
#error "MovableBakedGIFunctionLibrary.generated.h already included, missing '#pragma once' in MovableBakedGIFunctionLibrary.h"
#endif
#define MOVABLEBAKEDGI_MovableBakedGIFunctionLibrary_generated_h

#define FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MovableBakedGIFunctionLibrary_h_12_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execIsProjectUsingPluginGI); \
	DECLARE_FUNCTION(execEnableStaticDDGIPluginGIMode); \
	DECLARE_FUNCTION(execIsStaticDDGIEnabled); \
	DECLARE_FUNCTION(execSetStaticDDGIEnabled); \
	DECLARE_FUNCTION(execUploadStaticDDGIRenderData);


#define FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MovableBakedGIFunctionLibrary_h_12_INCLASS_NO_PURE_DECLS \
private: \
	static void StaticRegisterNativesUMovableBakedGIFunctionLibrary(); \
	friend struct Z_Construct_UClass_UMovableBakedGIFunctionLibrary_Statics; \
public: \
	DECLARE_CLASS(UMovableBakedGIFunctionLibrary, UBlueprintFunctionLibrary, COMPILED_IN_FLAGS(0), CASTCLASS_None, TEXT("/Script/MovableBakedGI"), NO_API) \
	DECLARE_SERIALIZER(UMovableBakedGIFunctionLibrary)


#define FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MovableBakedGIFunctionLibrary_h_12_ENHANCED_CONSTRUCTORS \
	/** Standard constructor, called after all reflected properties have been initialized */ \
	NO_API UMovableBakedGIFunctionLibrary(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()); \
private: \
	/** Private move- and copy-constructors, should never be used */ \
	UMovableBakedGIFunctionLibrary(UMovableBakedGIFunctionLibrary&&); \
	UMovableBakedGIFunctionLibrary(const UMovableBakedGIFunctionLibrary&); \
public: \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, UMovableBakedGIFunctionLibrary); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(UMovableBakedGIFunctionLibrary); \
	DEFINE_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(UMovableBakedGIFunctionLibrary) \
	NO_API virtual ~UMovableBakedGIFunctionLibrary();


#define FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MovableBakedGIFunctionLibrary_h_9_PROLOG
#define FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MovableBakedGIFunctionLibrary_h_12_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MovableBakedGIFunctionLibrary_h_12_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MovableBakedGIFunctionLibrary_h_12_INCLASS_NO_PURE_DECLS \
	FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MovableBakedGIFunctionLibrary_h_12_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


template<> MOVABLEBAKEDGI_API UClass* StaticClass<class UMovableBakedGIFunctionLibrary>();

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_Projekte_VRProject_Baker_Plugins_MovableBakedGI_Source_MovableBakedGI_Public_MovableBakedGIFunctionLibrary_h


PRAGMA_ENABLE_DEPRECATION_WARNINGS
