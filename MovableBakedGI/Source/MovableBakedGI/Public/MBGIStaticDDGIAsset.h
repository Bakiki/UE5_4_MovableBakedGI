#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "MBGIStaticDDGIAsset.generated.h"

struct FPropertyChangedEvent;
class UMBGIStateAsset;

static constexpr int32 MBGI_STATIC_DDGI_ASSET_VERSION = 1;
static constexpr int32 MBGI_RGBA16F_BYTES_PER_TEXEL = 8;
static constexpr int32 MBGI_BC_BYTES_PER_BLOCK = 16;   // BC6H and BC7 are both 16 bytes per 4x4 block

/** Stored pixel format of a baked atlas byte array. Uncompressed is the raw RGBA16F the bake produces; the
 *  block-compressed formats (opt-in via the bake setting) cut asset size + VRAM ~8x and sample identically in
 *  the shader (hardware bilinear on BC). Irradiance uses BC6H (HDR RGB); distance uses BC7 (LDR [0,1] moments). */
UENUM()
enum class EMBGIAtlasFormat : uint8
{
    RGBA16F = 0 UMETA(DisplayName="Uncompressed RGBA16F"),
    BC6H    = 1 UMETA(DisplayName="BC6H (HDR, RGB)"),
    BC7     = 2 UMETA(DisplayName="BC7 (LDR, RGBA)")
};

/** Bytes a baked atlas of the given size occupies in the given storage format: RGBA16F = W*H*8; BC6H/BC7 =
 *  ceil(W/4)*ceil(H/4)*16 (16 bytes per 4x4 block). Single source of truth shared by asset validation, the
 *  runtime upload, and the bake-time size guards so they all agree on the expected byte count for a format. */
inline int64 MBGIExpectedAtlasByteCount(FIntPoint AtlasSize, EMBGIAtlasFormat Format)
{
    if (AtlasSize.X <= 0 || AtlasSize.Y <= 0)
    {
        return 0;
    }
    if (Format == EMBGIAtlasFormat::RGBA16F)
    {
        return (int64)AtlasSize.X * AtlasSize.Y * MBGI_RGBA16F_BYTES_PER_TEXEL;
    }
    return (int64)((AtlasSize.X + 3) / 4) * ((AtlasSize.Y + 3) / 4) * MBGI_BC_BYTES_PER_BLOCK;
}

USTRUCT(BlueprintType)
struct MOVABLEBAKEDGI_API FMBGIDDGIState
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI")
    FName StateName = NAME_None;

    /** Flattened irradiance octahedral atlas bytes. One bordered tile per probe. Raw = RGBA16F (8 bytes/texel);
     *  when IrradianceFormat is BC6H these are 4x4 block-compressed bytes (16 bytes/block). */
    UPROPERTY()
    TArray<uint8> IrradianceData;

    /** Flattened distance/visibility octahedral atlas bytes. R=mean/max, G=meanSq/max^2, B=hit ratio, A=1.
     *  Raw = RGBA16F (8 bytes/texel); when DistanceFormat is BC7 these are 4x4 block-compressed bytes (16/block). */
    UPROPERTY()
    TArray<uint8> DistanceData;

    /** Pixel format the IrradianceData bytes are stored in (RGBA16F or BC6H). Set by the bake; drives the runtime
     *  texture format. Absent on legacy assets = defaults to RGBA16F (correct for everything baked before compression). */
    UPROPERTY()
    EMBGIAtlasFormat IrradianceFormat = EMBGIAtlasFormat::RGBA16F;

    /** Pixel format the DistanceData bytes are stored in (RGBA16F or BC7). Set by the bake. Legacy default RGBA16F. */
    UPROPERTY()
    EMBGIAtlasFormat DistanceFormat = EMBGIAtlasFormat::RGBA16F;

    /** Optional per-probe relocation, one RGBA16F texel per probe (xyz = world offset cm, w = active). Empty = probes on grid. */
    UPROPERTY()
    TArray<uint8> ProbeOffsetData;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Static DDGI|Bake Metadata")
    FGuid BakeGuid;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Static DDGI|Bake Metadata")
    FDateTime BakeTime;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Static DDGI|Bake Metadata")
    FTransform BakedVolumeTransform = FTransform::Identity;

    /** Probe grid this state was actually baked at. Guards against blending/showing states baked at a
     *  different layout: ProbeCounts is asset-wide but each state stores its own atlas, and a state baked at
     *  a different grid - even the same total with a different X/Y/Z split - reads back scrambled through the
     *  current addressing. Zero = legacy/unknown (baked before this field; falls back to the byte-size guard). */
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Static DDGI|Bake Metadata")
    FIntVector BakedProbeCounts = FIntVector::ZeroValue;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Static DDGI|Bake Metadata")
    int64 DataHash = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Static DDGI|Bake Metadata")
    int32 RaysPerProbe = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Static DDGI|Bake Metadata")
    int32 BounceCount = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Static DDGI|Bake Metadata")
    int32 RandomSeed = 0;

    bool HasData() const { return IrradianceData.Num() > 0 && DistanceData.Num() > 0; }
};

UCLASS(BlueprintType)
class MOVABLEBAKEDGI_API UMBGIStaticDDGIAsset : public UDataAsset
{
    GENERATED_BODY()

public:
#if WITH_EDITOR
    virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif
    /** Regular probe grid in local volume space. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Layout")
    FIntVector ProbeCounts = FIntVector(16, 8, 16);

    /** Local half extent in centimeters used by the bake and runtime volume mapping. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Layout")
    FVector VolumeLocalExtent = FVector(500.0, 500.0, 300.0);

    /** Informational spacing in centimeters. Kept in the asset so changed probe density is explicit. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Layout")
    float ProbeSpacingCm = 100.0f;

    /** Maximum ray distance used for distance moment normalization. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Bake")
    float MaxTraceDistanceCm = 10000.0f;

    /** Directional irradiance tile size without the 1-pixel border. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Atlas", meta=(ClampMin="4", ClampMax="32"))
    int32 IrradianceOctSize = 8;

    /** Directional distance tile size without the 1-pixel border. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|Atlas", meta=(ClampMin="4", ClampMax="64"))
    int32 DistanceOctSize = 16;

    /** Draggable, standalone baked lighting states. Create UMBGIStateAsset assets (or let a bake create one)
     *  and drag them here; the volume selects among them by State A / State B index. Order is the index. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Static DDGI|States")
    TArray<TObjectPtr<UMBGIStateAsset>> StateAssets;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Static DDGI|Versioning")
    int32 AssetVersion = MBGI_STATIC_DDGI_ASSET_VERSION;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Static DDGI|Versioning")
    int64 BakeSettingsHash = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Static DDGI|Versioning")
    int64 DataHash = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Static DDGI|Versioning")
    FString EngineVersion;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Static DDGI|Versioning")
    FString PluginVersion = TEXT("1.1.0");

    UFUNCTION(BlueprintCallable, Category="Static DDGI")
    bool IsStateIndexValid(int32 Index) const;

    UFUNCTION(BlueprintCallable, Category="Static DDGI")
    int32 GetProbeCount() const;

    UFUNCTION(BlueprintCallable, Category="Static DDGI")
    FIntPoint GetIrradianceAtlasSize() const;

    UFUNCTION(BlueprintCallable, Category="Static DDGI")
    FIntPoint GetDistanceAtlasSize() const;

    UFUNCTION(BlueprintCallable, Category="Static DDGI")
    bool ValidateAsset(FText& OutMessage) const;

    const FMBGIDDGIState* GetState(int32 Index) const;
    FMBGIDDGIState* GetMutableState(int32 Index);
    void UpdateCombinedDataHash();

    int32 GetIrradianceTileOuterSize() const { return IrradianceOctSize + 2; }
    int32 GetDistanceTileOuterSize() const { return DistanceOctSize + 2; }
    int32 GetExpectedIrradianceTexelCount() const;
    int32 GetExpectedDistanceTexelCount() const;
    int32 GetExpectedIrradianceByteCount() const;
    int32 GetExpectedDistanceByteCount() const;
};
