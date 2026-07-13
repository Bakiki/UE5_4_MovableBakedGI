#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "MovableBakedGIFunctionLibrary.generated.h"

class UObject;

UCLASS()
class MOVABLEBAKEDGI_API UMovableBakedGIFunctionLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category="Static DDGI", meta=(WorldContext="WorldContextObject"))
    static int32 UploadStaticDDGIRenderData(UObject* WorldContextObject);

    UFUNCTION(BlueprintCallable, Category="Static DDGI")
    static void SetStaticDDGIEnabled(bool bEnable);

    UFUNCTION(BlueprintPure, Category="Static DDGI")
    static bool IsStaticDDGIEnabled();

    UFUNCTION(BlueprintCallable, Category="Static DDGI")
    static void EnableStaticDDGIPluginGIMode(bool bEnable);

    UFUNCTION(BlueprintPure, Category="Static DDGI")
    static bool IsProjectUsingPluginGI();
};
