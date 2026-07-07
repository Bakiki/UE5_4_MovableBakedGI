#pragma once

#include "CoreMinimal.h"
#include "Components/PrimitiveComponent.h"
#include "MovableBakedGIVolumeComponent.generated.h"

class UMBGIStaticDDGIAsset;
class UMBGIDDGIBakeSettings;
struct FMBGIDDGIState;
struct FPropertyChangedEvent;

UCLASS(ClassGroup=(Rendering), meta=(BlueprintSpawnableComponent))
class MOVABLEBAKEDGI_API UMovableBakedGIVolumeComponent : public UPrimitiveComponent
{
    GENERATED_BODY()

public:
    UMovableBakedGIVolumeComponent();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI")
    TObjectPtr<UMBGIStaticDDGIAsset> DDGIAsset;

#if WITH_EDITORONLY_DATA
    UPROPERTY(EditAnywhere, Category="Static DDGI|Bake", meta=(DisplayName="Bake Settings"))
    TObjectPtr<UMBGIDDGIBakeSettings> BakeSettings;
#endif

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI", meta=(ClampMin="0"))
    int32 StateAIndex = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI", meta=(ClampMin="0"))
    int32 StateBIndex = 1;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, BlueprintSetter=SetBlendAlpha, Category="Static DDGI", meta=(ClampMin="0.0", ClampMax="1.0"))
    float BlendAlpha = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI", meta=(ClampMin="0.0"))
    float Intensity = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI", meta=(ClampMin="0.0", UIMin="0.0", UIMax="10.0"))
    float NormalBiasCm = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI", meta=(ClampMin="0.0", UIMin="0.0", UIMax="10.0"))
    float ViewBiasCm = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI")
    int32 Priority = 0;

    UFUNCTION(BlueprintSetter, Category="Static DDGI")
    void SetBlendAlpha(float NewBlendAlpha);

    UFUNCTION(BlueprintCallable, Category="Static DDGI")
    void SetStateAIndex(int32 NewStateAIndex);

    UFUNCTION(BlueprintCallable, Category="Static DDGI")
    void SetStateBIndex(int32 NewStateBIndex);

    UFUNCTION(CallInEditor, BlueprintCallable, Category="Static DDGI")
    void ApplyAsset();

    UFUNCTION(CallInEditor, BlueprintCallable, Category="Static DDGI")
    bool ValidateAsset(FText& OutMessage) const;

    void NotifyAssetChanged();
    void NotifyBakeCompleted(int32 BakedStateIndex);

    FMatrix GetWorldToVolumeNDC() const;
    uint32 GetVolumeId() const { return VolumeId; }

    void QueueRenderStateUpdate(bool bUploadResources);
    void QueueRenderStateRemove();

    static void GetActiveVolumes(TArray<UMovableBakedGIVolumeComponent*>& OutVolumes, const UWorld* World = nullptr, bool bRequireValidAsset = true);
    static UMovableBakedGIVolumeComponent* GetFirstActiveVolume(const UWorld* World = nullptr);

protected:
    virtual void PostLoad() override;
    virtual void OnRegister() override;
    virtual void OnUnregister() override;
    virtual void OnUpdateTransform(EUpdateTransformFlags UpdateTransformFlags, ETeleportType Teleport) override;

#if WITH_EDITOR
    virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif

    virtual FPrimitiveSceneProxy* CreateSceneProxy() override;
    virtual FBoxSphereBounds CalcBounds(const FTransform& LocalToWorld) const override;

private:
    bool HasValidRuntimeState() const;
    bool BuildRenderUploadPayload(struct FMBGIStaticDDGIUploadPayload& OutPayload) const;
    void QueueRenderStateUpdateInternal(bool bUploadResources);

    uint32 VolumeId = 0;
    uint32 LastUploadedRuntimeHash = 0;
};
