#pragma once

#include "CoreMinimal.h"
#include "Components/PrimitiveComponent.h"
#include "MovableBakedGIVolumeComponent.generated.h"

class UMBGIStaticDDGIAsset;
class UMaterialInterface;
class UMBGIDDGIBakeSettings;
class UTextureRenderTarget2D;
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

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI", meta=(ClampMin="0", ClampMax="256", UIMin="0", UIMax="16"))
    int32 StateAIndex = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI", meta=(ClampMin="0", ClampMax="256", UIMin="0", UIMax="16"))
    int32 StateBIndex = 1;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, BlueprintSetter=SetBlendAlpha, Category="Static DDGI|Runtime Shader", meta=(DisplayName="Blend Alpha", ClampMin="0.0", ClampMax="1.0"))
    float BlendAlpha = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, BlueprintSetter=SetIntensity, Category="Static DDGI|Runtime Shader", meta=(DisplayName="Intensity", ClampMin="0.0", UIMin="0.0", UIMax="5.0"))
    float Intensity = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI")
    int32 Priority = 0;

    // Plugin sky fill (use with the engine Skylight OFF). Adds a flat SkyColour * IntensityScale * albedo fill
    // so objects OUTSIDE any volume still get lit, while Exclude From Bounding Box fades that fill out INSIDE
    // the volume so the interior is lit by the occlusion-aware baked GI instead of a flat flood. VR-cheap - no
    // engine Skylight or DFAO required. Debug view 17 shows the fill in isolation.
    /** Drive the sky from a material (blend HDRIs, gradients, day/night, etc.) instead of a flat colour. The
     *  material is rendered once to an equirectangular environment texture that the bake (missed rays) and the
     *  runtime fill sample; a material can't be evaluated per-ray directly, so changing it needs a re-bake. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Sky", meta=(DisplayName="Use Sky Material"))
    bool bUseSkyMaterial = false;

    /** Equirectangular sky material (UV = lat/long). For an equirect HDRI just sample it by UV and blend. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Sky", meta=(DisplayName="Sky Material", EditCondition="bUseSkyMaterial"))
    TObjectPtr<UMaterialInterface> SkyMaterial;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Sky", meta=(DisplayName="Sky Colour", EditCondition="!bUseSkyMaterial"))
    FLinearColor SkyColor = FLinearColor(0.34f, 0.46f, 0.72f);

    /** Brightness of the plugin's sky fill (0 = off). Applied everywhere; reduced inside the box by Exclude From Bounding Box. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Sky", meta=(DisplayName="Skylight Intensity Scale", ClampMin="0.0", UIMin="0.0", UIMax="4.0"))
    float SkyLightIntensityScale = 0.0f;

    /** How much the sky fill is faded out inside this volume. 1 = interior lit by GI only (no fill); 0 = fill applies inside too. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Sky", meta=(DisplayName="Exclude From Bounding Box", ClampMin="0.0", ClampMax="1.0", UIMin="0.0", UIMax="1.0"))
    float ExcludeFromBoundingBox = 1.0f;

    // NOTE: the legacy per-actor "runtime shader" tweaks (neutral-ambient reject, colour-bleed boost,
    // sky-colour reject, indirect curve LUT, probe-blend sharpness, normal/view bias) were removed. They were
    // tuned for the deprecated bake and distorted the GI; the runtime now shows the baked GI undistorted.

    UFUNCTION(BlueprintSetter, Category="Static DDGI")
    void SetBlendAlpha(float NewBlendAlpha);

    UFUNCTION(BlueprintSetter, Category="Static DDGI")
    void SetIntensity(float NewIntensity);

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

    void RefreshViewportDebugProxy();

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

    // Renders SkyMaterial to SkyRuntimeRT (small equirect) so the outside-volume sky fill can sample the real
    // sky by normal instead of a flat colour. No-op / cleared when Use Sky Material is off. Runtime-capable.
    void UpdateRuntimeSkyRenderTarget();

    UPROPERTY(Transient)
    TObjectPtr<UTextureRenderTarget2D> SkyRuntimeRT;

    // Which material SkyRuntimeRT was last rendered from, so the (expensive) DrawMaterialToRenderTarget only
    // runs when the sky material actually changes - not on every render-state push (e.g. box-handle drags).
    UPROPERTY(Transient)
    TObjectPtr<UMaterialInterface> LastRenderedSkyMaterial;

    uint32 VolumeId = 0;
    uint32 LastUploadedRuntimeHash = 0;
};
