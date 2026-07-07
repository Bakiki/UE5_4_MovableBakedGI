#include "MovableBakedGIVolumeBaker.h"

#include "Async/ParallelFor.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/LightComponent.h"
#include "Components/LocalLightComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/SpotLightComponent.h"
#include "Containers/Ticker.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/SceneCaptureComponentCube.h"
#include "Engine/DirectionalLight.h"
#include "Engine/TextureRenderTargetCube.h"
#include "Engine/Scene.h"
#include "Engine/Light.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "HAL/FileManager.h"
#include "HAL/PlatformTime.h"
#include "GameFramework/Actor.h"
#include "MBGIDDGIBakeSettings.h"
#include "MBGIStaticDDGIAsset.h"
#include "Math/Float16Color.h"
#include "Misc/Crc.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "RenderingThread.h"
#include "RHICommandList.h"
#include "TextureResource.h"
#include "MovableBakedGIVolumeComponent.h"
#include "MovableBakedGIDxrBake.h"
#include "Templates/Casts.h"
#include "UObject/Package.h"

#include <cfloat>

namespace MBGIStaticDDGIBaker
{
    enum class EStaticBakeLightType : uint8
    {
        Directional,
        Local,
        Spot
    };

    struct FStaticBakeLightSample
    {
        EStaticBakeLightType Type = EStaticBakeLightType::Directional;
        FVector Position = FVector::ZeroVector;
        FVector DirectionToLight = FVector::UpVector;
        FVector SpotDirection = -FVector::UpVector;
        FLinearColor Color = FLinearColor::White;
        float Intensity = 1.0f;
        float AttenuationRadius = 1000.0f;
        float InnerConeCos = 0.0f;
        float OuterConeCos = 0.0f;
    };

    struct FTraceBakeContext
    {
        UWorld* World = nullptr;
        const UMBGIDDGIBakeSettings* Settings = nullptr;
        const UMovableBakedGIVolumeComponent* Component = nullptr;
        TArray<FStaticBakeLightSample> Lights;
        FCollisionQueryParams TraceParams;
        int32 BounceSamplesPerHit = 1;
        int32 IrradianceSamplesPerTexel = 1;
        int32 IgnoredSkeletalMeshComponentCount = 0;
    };

    struct FProbeBakeWorkItem
    {
        int32 ProbeLinear = INDEX_NONE;
        FVector ProbeWorld = FVector::ZeroVector;
        FIntPoint IrradianceTileOrigin = FIntPoint::ZeroValue;
        FIntPoint DistanceTileOrigin = FIntPoint::ZeroValue;
    };

    struct FBakeWorkStats
    {
        int64 IrradianceSampleCount = 0;
        int64 FireflyClampCount = 0;
        int64 DistanceRayCount = 0;
        int64 DistanceHitCount = 0;
    };

    /**
     * RTXGI-style intermediate probe ray record.
     * Phase A.4 deliberately separates "trace rays" from "update probe atlases" so raw ray
     * directions are never written directly as visible octahedral irradiance texels.
     */
    struct FProbeRayDataSample
    {
        FVector WorldDirection = FVector::UpVector;
        FLinearColor Radiance = FLinearColor::Black;
        float NormalizedDistance = 1.0f;
        float NormalizedDistanceSquared = 1.0f;
        float HitRatio = 0.0f;
    };

    struct FBakeValidationStats
    {
        int64 IrradianceTexelCount = 0;
        int64 DistanceTexelCount = 0;
        int64 InvalidFloatCount = 0;
        double IrradianceLuminanceSum = 0.0;
        double DistanceMeanSum = 0.0;
        double HitRatioSum = 0.0;
        float MinIrradianceLuminance = 3.402823466e+38F;
        float MaxIrradianceLuminance = 0.0f;

        float GetAverageIrradianceLuminance() const
        {
            return IrradianceTexelCount > 0 ? static_cast<float>(IrradianceLuminanceSum / static_cast<double>(IrradianceTexelCount)) : 0.0f;
        }

        float GetAverageDistanceMean() const
        {
            return DistanceTexelCount > 0 ? static_cast<float>(DistanceMeanSum / static_cast<double>(DistanceTexelCount)) : 0.0f;
        }

        float GetAverageHitRatio() const
        {
            return DistanceTexelCount > 0 ? static_cast<float>(HitRatioSum / static_cast<double>(DistanceTexelCount)) : 0.0f;
        }

        bool IsValid() const
        {
            return InvalidFloatCount == 0 && IrradianceTexelCount > 0 && DistanceTexelCount > 0;
        }
    };

    static float GetColorLuminance(const FLinearColor& Color)
    {
        return Color.R * 0.2126f + Color.G * 0.7152f + Color.B * 0.0722f;
    }

    static bool IsFiniteColor(const FLinearColor& Color)
    {
        return FMath::IsFinite(Color.R) && FMath::IsFinite(Color.G) && FMath::IsFinite(Color.B) && FMath::IsFinite(Color.A);
    }

    static int32 MakeDeterministicSampleSeed(int32 BaseSeed, int32 ProbeLinear, int32 TexelX, int32 TexelY, int32 SampleIndex)
    {
        uint32 Seed = static_cast<uint32>(BaseSeed);
        Seed ^= static_cast<uint32>(ProbeLinear + 1) * 747796405u;
        Seed ^= static_cast<uint32>(TexelX + 17) * 2891336453u;
        Seed ^= static_cast<uint32>(TexelY + 31) * 277803737u;
        Seed ^= static_cast<uint32>(SampleIndex + 101) * 1597334677u;
        Seed ^= Seed >> 16;
        Seed *= 2246822519u;
        Seed ^= Seed >> 13;
        Seed *= 3266489917u;
        Seed ^= Seed >> 16;
        return static_cast<int32>(Seed & 0x7fffffff);
    }

    static float DeterministicFraction01(int32 Seed)
    {
        return static_cast<float>(static_cast<uint32>(Seed) & 0x00ffffffu) / 16777216.0f;
    }

    static float RadicalInverseVanDerCorput(uint32 Bits)
    {
        Bits = (Bits << 16u) | (Bits >> 16u);
        Bits = ((Bits & 0x55555555u) << 1u) | ((Bits & 0xAAAAAAAAu) >> 1u);
        Bits = ((Bits & 0x33333333u) << 2u) | ((Bits & 0xCCCCCCCCu) >> 2u);
        Bits = ((Bits & 0x0F0F0F0Fu) << 4u) | ((Bits & 0xF0F0F0F0u) >> 4u);
        Bits = ((Bits & 0x00FF00FFu) << 8u) | ((Bits & 0xFF00FF00u) >> 8u);
        return static_cast<float>(Bits) * 2.3283064365386963e-10f;
    }

    static FLinearColor ClampFireflyRadiance(const FLinearColor& InColor, float LuminanceClamp, bool& bOutClamped)
    {
        bOutClamped = false;
        if (!IsFiniteColor(InColor))
        {
            bOutClamped = true;
            return FLinearColor::Black;
        }

        FLinearColor Color = InColor.GetClamped(0.0f, FLT_MAX);
        const float ClampValue = FMath::Max(0.0f, LuminanceClamp);
        if (ClampValue <= 0.0f)
        {
            return Color;
        }

        const float Luminance = GetColorLuminance(Color);
        if (FMath::IsFinite(Luminance) && Luminance > ClampValue && Luminance > SMALL_NUMBER)
        {
            Color *= ClampValue / Luminance;
            bOutClamped = true;
        }
        return Color;
    }

    static FVector OctaDecode(const FVector2D& Encoded)
    {
        FVector2D F = Encoded * 2.0 - FVector2D(1.0, 1.0);
        FVector N(F.X, F.Y, 1.0 - FMath::Abs(F.X) - FMath::Abs(F.Y));
        if (N.Z < 0.0)
        {
            const double X = (1.0 - FMath::Abs(N.Y)) * (N.X >= 0.0 ? 1.0 : -1.0);
            const double Y = (1.0 - FMath::Abs(N.X)) * (N.Y >= 0.0 ? 1.0 : -1.0);
            N.X = X;
            N.Y = Y;
        }
        return N.GetSafeNormal(SMALL_NUMBER, FVector::UpVector);
    }

    static FIntPoint GetProbeTileOrigin(const UMBGIStaticDDGIAsset* Asset, int32 ProbeLinearIndex, bool bIrradiance)
    {
        const FIntPoint AtlasSize = bIrradiance ? Asset->GetIrradianceAtlasSize() : Asset->GetDistanceAtlasSize();
        const int32 TileOuterSize = bIrradiance ? Asset->GetIrradianceTileOuterSize() : Asset->GetDistanceTileOuterSize();
        const int32 TilesPerRow = FMath::Max(1, AtlasSize.X / FMath::Max(1, TileOuterSize));
        return FIntPoint((ProbeLinearIndex % TilesPerRow) * TileOuterSize, (ProbeLinearIndex / TilesPerRow) * TileOuterSize);
    }

    static uint8* GetRGBA16FTexelPtr(TArray<uint8>& AtlasData, int32 TexelIndex)
    {
        return AtlasData.GetData() + TexelIndex * MBGI_RGBA16F_BYTES_PER_TEXEL;
    }

    static const uint8* GetRGBA16FTexelPtr(const TArray<uint8>& AtlasData, int32 TexelIndex)
    {
        return AtlasData.GetData() + TexelIndex * MBGI_RGBA16F_BYTES_PER_TEXEL;
    }

    static void WriteRGBA16FTexel(TArray<uint8>& AtlasData, int32 TexelIndex, const FLinearColor& Color)
    {
        const FFloat16Color HalfColor(Color);
        FMemory::Memcpy(GetRGBA16FTexelPtr(AtlasData, TexelIndex), &HalfColor, MBGI_RGBA16F_BYTES_PER_TEXEL);
    }

    static FLinearColor ReadRGBA16FTexel(const TArray<uint8>& AtlasData, int32 TexelIndex)
    {
        FFloat16Color HalfColor;
        FMemory::Memcpy(&HalfColor, GetRGBA16FTexelPtr(AtlasData, TexelIndex), MBGI_RGBA16F_BYTES_PER_TEXEL);
        return FLinearColor(HalfColor);
    }

    static void CopyTileBorders(TArray<uint8>& AtlasData, const FIntPoint AtlasSize, const FIntPoint Origin, int32 OctSize)
    {
        const int32 Outer = OctSize + 2;
        auto CopyPixel = [&AtlasData, AtlasSize](int32 DstX, int32 DstY, int32 SrcX, int32 SrcY)
        {
            if (DstX >= 0 && DstY >= 0 && DstX < AtlasSize.X && DstY < AtlasSize.Y && SrcX >= 0 && SrcY >= 0 && SrcX < AtlasSize.X && SrcY < AtlasSize.Y)
            {
                const int32 DstIndex = DstY * AtlasSize.X + DstX;
                const int32 SrcIndex = SrcY * AtlasSize.X + SrcX;
                FMemory::Memcpy(GetRGBA16FTexelPtr(AtlasData, DstIndex), GetRGBA16FTexelPtr(AtlasData, SrcIndex), MBGI_RGBA16F_BYTES_PER_TEXEL);
            }
        };

        for (int32 I = 0; I < OctSize; ++I)
        {
            CopyPixel(Origin.X + 1 + I, Origin.Y, Origin.X + 1 + I, Origin.Y + 1);
            CopyPixel(Origin.X + 1 + I, Origin.Y + Outer - 1, Origin.X + 1 + I, Origin.Y + Outer - 2);
            CopyPixel(Origin.X, Origin.Y + 1 + I, Origin.X + 1, Origin.Y + 1 + I);
            CopyPixel(Origin.X + Outer - 1, Origin.Y + 1 + I, Origin.X + Outer - 2, Origin.Y + 1 + I);
        }

        CopyPixel(Origin.X, Origin.Y, Origin.X + 1, Origin.Y + 1);
        CopyPixel(Origin.X + Outer - 1, Origin.Y, Origin.X + Outer - 2, Origin.Y + 1);
        CopyPixel(Origin.X, Origin.Y + Outer - 1, Origin.X + 1, Origin.Y + Outer - 2);
        CopyPixel(Origin.X + Outer - 1, Origin.Y + Outer - 1, Origin.X + Outer - 2, Origin.Y + Outer - 2);
    }

    static void FilterIrradianceProbeTile(TArray<uint8>& AtlasData, const FIntPoint AtlasSize, const FIntPoint Origin, int32 OctSize, int32 Passes, float Strength, float ClampValue)
    {
        Passes = FMath::Clamp(Passes, 0, 4);
        Strength = FMath::Clamp(Strength, 0.0f, 1.0f);
        ClampValue = FMath::Max(1.0f, ClampValue);
        if (Passes <= 0 || Strength <= 0.0f || OctSize <= 1)
        {
            return;
        }

        TArray<FLinearColor> Src;
        TArray<FLinearColor> Dst;
        Src.SetNumZeroed(OctSize * OctSize);
        Dst.SetNumZeroed(OctSize * OctSize);

        auto TileIndex = [OctSize](int32 X, int32 Y)
        {
            return Y * OctSize + X;
        };

        for (int32 Pass = 0; Pass < Passes; ++Pass)
        {
            for (int32 Y = 0; Y < OctSize; ++Y)
            {
                for (int32 X = 0; X < OctSize; ++X)
                {
                    const int32 PixelIndex = (Origin.Y + 1 + Y) * AtlasSize.X + (Origin.X + 1 + X);
                    Src[TileIndex(X, Y)] = ReadRGBA16FTexel(AtlasData, PixelIndex).GetClamped(0.0f, ClampValue);
                }
            }

            for (int32 Y = 0; Y < OctSize; ++Y)
            {
                for (int32 X = 0; X < OctSize; ++X)
                {
                    const FVector2D CenterUV(
                        OctSize > 1 ? static_cast<double>(X) / static_cast<double>(OctSize - 1) : 0.5,
                        OctSize > 1 ? static_cast<double>(Y) / static_cast<double>(OctSize - 1) : 0.5);
                    const FVector CenterDir = OctaDecode(CenterUV);

                    FLinearColor Sum = FLinearColor::Black;
                    float WeightSum = 0.0f;

                    for (int32 Oy = -1; Oy <= 1; ++Oy)
                    {
                        for (int32 Ox = -1; Ox <= 1; ++Ox)
                        {
                            const int32 SX = FMath::Clamp(X + Ox, 0, OctSize - 1);
                            const int32 SY = FMath::Clamp(Y + Oy, 0, OctSize - 1);
                            const FVector2D SampleUV(
                                OctSize > 1 ? static_cast<double>(SX) / static_cast<double>(OctSize - 1) : 0.5,
                                OctSize > 1 ? static_cast<double>(SY) / static_cast<double>(OctSize - 1) : 0.5);
                            const FVector SampleDir = OctaDecode(SampleUV);

                            const float Angular = FMath::Clamp(static_cast<float>(FVector::DotProduct(CenterDir, SampleDir)), 0.0f, 1.0f);
                            const float CenterBoost = (Ox == 0 && Oy == 0) ? 2.0f : 1.0f;
                            const float Weight = CenterBoost * FMath::Pow(Angular, 12.0f);
                            Sum += Src[TileIndex(SX, SY)] * Weight;
                            WeightSum += Weight;
                        }
                    }

                    const FLinearColor Filtered = WeightSum > SMALL_NUMBER ? Sum / WeightSum : Src[TileIndex(X, Y)];
                    Dst[TileIndex(X, Y)] = (Src[TileIndex(X, Y)] + (Filtered - Src[TileIndex(X, Y)]) * Strength).GetClamped(0.0f, ClampValue);
                }
            }

            for (int32 Y = 0; Y < OctSize; ++Y)
            {
                for (int32 X = 0; X < OctSize; ++X)
                {
                    const int32 PixelIndex = (Origin.Y + 1 + Y) * AtlasSize.X + (Origin.X + 1 + X);
                    WriteRGBA16FTexel(AtlasData, PixelIndex, Dst[TileIndex(X, Y)]);
                }
            }

            CopyTileBorders(AtlasData, AtlasSize, Origin, OctSize);
        }
    }

    static FVector GetCubeFaceForward(ECubeFace Face)
    {
        switch (Face)
        {
        case CubeFace_PosX: return FVector::ForwardVector;
        case CubeFace_NegX: return -FVector::ForwardVector;
        case CubeFace_PosY: return FVector::RightVector;
        case CubeFace_NegY: return -FVector::RightVector;
        case CubeFace_PosZ: return FVector::UpVector;
        case CubeFace_NegZ: return -FVector::UpVector;
        default: return FVector::ForwardVector;
        }
    }

    static FVector GetCubeFacePixelDirection(ECubeFace Face, int32 X, int32 Y, int32 Resolution)
    {
        const float InvResolution = Resolution > 0 ? 1.0f / static_cast<float>(Resolution) : 1.0f;
        const float U = ((static_cast<float>(X) + 0.5f) * InvResolution) * 2.0f - 1.0f;
        const float V = 1.0f - ((static_cast<float>(Y) + 0.5f) * InvResolution) * 2.0f;

        FVector Direction = FVector::ForwardVector;
        switch (Face)
        {
        case CubeFace_PosX:
            Direction = FVector(1.0, U, V);
            break;
        case CubeFace_NegX:
            Direction = FVector(-1.0, -U, V);
            break;
        case CubeFace_PosY:
            Direction = FVector(-U, 1.0, V);
            break;
        case CubeFace_NegY:
            Direction = FVector(U, -1.0, V);
            break;
        case CubeFace_PosZ:
            Direction = FVector(U, -V, 1.0);
            break;
        case CubeFace_NegZ:
            Direction = FVector(U, V, -1.0);
            break;
        default:
            Direction = FVector::ForwardVector;
            break;
        }

        return Direction.GetSafeNormal(SMALL_NUMBER, GetCubeFaceForward(Face));
    }

    static bool ReadProbeCaptureCubeFaces(UTextureRenderTargetCube* RenderTarget, int32 Resolution, TArray<TArray<FFloat16Color>>& OutFacePixels)
    {
        OutFacePixels.Reset();
        if (!RenderTarget || Resolution <= 0)
        {
            return false;
        }

        FTextureRenderTargetResource* Resource = RenderTarget->GameThread_GetRenderTargetResource();
        if (!Resource)
        {
            return false;
        }

        FTextureRHIRef TextureRHI = Resource->GetRenderTargetTexture();
        if (!TextureRHI.IsValid())
        {
            return false;
        }

        OutFacePixels.SetNum(6);
        for (TArray<FFloat16Color>& FacePixels : OutFacePixels)
        {
            FacePixels.SetNumZeroed(Resolution * Resolution);
        }

        ENQUEUE_RENDER_COMMAND(MBGIReadProbeCaptureCubeFaces)(
            [TextureRHI, Resolution, &OutFacePixels](FRHICommandListImmediate& RHICmdList)
            {
                RHICmdList.ReadSurfaceFloatData(TextureRHI, FIntRect(0, 0, Resolution, Resolution), OutFacePixels[0], CubeFace_PosX, 0, 0);
                RHICmdList.ReadSurfaceFloatData(TextureRHI, FIntRect(0, 0, Resolution, Resolution), OutFacePixels[1], CubeFace_NegX, 0, 0);
                RHICmdList.ReadSurfaceFloatData(TextureRHI, FIntRect(0, 0, Resolution, Resolution), OutFacePixels[2], CubeFace_PosY, 0, 0);
                RHICmdList.ReadSurfaceFloatData(TextureRHI, FIntRect(0, 0, Resolution, Resolution), OutFacePixels[3], CubeFace_NegY, 0, 0);
                RHICmdList.ReadSurfaceFloatData(TextureRHI, FIntRect(0, 0, Resolution, Resolution), OutFacePixels[4], CubeFace_PosZ, 0, 0);
                RHICmdList.ReadSurfaceFloatData(TextureRHI, FIntRect(0, 0, Resolution, Resolution), OutFacePixels[5], CubeFace_NegZ, 0, 0);
            });
        FlushRenderingCommands();

        for (const TArray<FFloat16Color>& FacePixels : OutFacePixels)
        {
            if (FacePixels.Num() != Resolution * Resolution)
            {
                return false;
            }
        }

        return true;
    }

    static float GetLocalLightAttenuation(float DistanceCm, float RadiusCm)
    {
        if (RadiusCm <= KINDA_SMALL_NUMBER || DistanceCm >= RadiusCm)
        {
            return 0.0f;
        }

        const float Normalized = FMath::Clamp(1.0f - DistanceCm / RadiusCm, 0.0f, 1.0f);
        return Normalized * Normalized;
    }

    static float GetSpotConeAttenuation(const FStaticBakeLightSample& Light, const FVector& DirectionFromLightToPoint)
    {
        if (Light.Type != EStaticBakeLightType::Spot)
        {
            return 1.0f;
        }

        const float CosAngle = static_cast<float>(FVector::DotProduct(DirectionFromLightToPoint, Light.SpotDirection));
        if (CosAngle <= Light.OuterConeCos)
        {
            return 0.0f;
        }
        if (CosAngle >= Light.InnerConeCos)
        {
            return 1.0f;
        }

        return FMath::Clamp((CosAngle - Light.OuterConeCos) / FMath::Max(0.001f, Light.InnerConeCos - Light.OuterConeCos), 0.0f, 1.0f);
    }

    static int32 AddIgnoredSkeletalMeshComponents(UWorld* World, FCollisionQueryParams& TraceParams)
    {
        if (!World)
        {
            return 0;
        }

        int32 IgnoredCount = 0;
        for (TActorIterator<AActor> It(World); It; ++It)
        {
            AActor* Actor = *It;
            if (!Actor)
            {
                continue;
            }

            TArray<USkeletalMeshComponent*> SkeletalMeshComponents;
            Actor->GetComponents<USkeletalMeshComponent>(SkeletalMeshComponents);
            for (USkeletalMeshComponent* SkeletalMeshComponent : SkeletalMeshComponents)
            {
                if (!SkeletalMeshComponent)
                {
                    continue;
                }

                TraceParams.AddIgnoredComponent(SkeletalMeshComponent);
                ++IgnoredCount;
            }
        }

        return IgnoredCount;
    }

    static void CollectSceneLights(UWorld* World, TArray<FStaticBakeLightSample>& OutLights, const UMBGIDDGIBakeSettings* Settings)
    {
        if (!World || !Settings || !Settings->bUseDirectionalLights)
        {
            return;
        }

        for (TActorIterator<ALight> It(World); It; ++It)
        {
            ALight* LightActor = *It;
            ULightComponent* Light = LightActor ? LightActor->GetLightComponent() : nullptr;
            if (!Light || !Light->IsVisible())
            {
                continue;
            }

            FStaticBakeLightSample Sample;
            Sample.Color = Light->GetLightColor();
            Sample.Intensity = Light->Intensity * Settings->DirectLightIntensityScale / UE_PI;

            if (const UDirectionalLightComponent* Directional = Cast<UDirectionalLightComponent>(Light))
            {
                Sample.Type = EStaticBakeLightType::Directional;
                Sample.DirectionToLight = -Directional->GetComponentTransform().GetUnitAxis(EAxis::X);
                OutLights.Add(Sample);
                continue;
            }

            if (const ULocalLightComponent* Local = Cast<ULocalLightComponent>(Light))
            {
                Sample.Type = Cast<USpotLightComponent>(Light) ? EStaticBakeLightType::Spot : EStaticBakeLightType::Local;
                Sample.Position = Local->GetComponentLocation();
                Sample.AttenuationRadius = FMath::Max(1.0f, Local->AttenuationRadius);

                if (const USpotLightComponent* Spot = Cast<USpotLightComponent>(Light))
                {
                    Sample.SpotDirection = Spot->GetComponentTransform().GetUnitAxis(EAxis::X).GetSafeNormal(SMALL_NUMBER, FVector::ForwardVector);
                    Sample.InnerConeCos = FMath::Cos(FMath::DegreesToRadians(Spot->InnerConeAngle));
                    Sample.OuterConeCos = FMath::Cos(FMath::DegreesToRadians(Spot->OuterConeAngle));
                    if (Sample.InnerConeCos < Sample.OuterConeCos)
                    {
                        Swap(Sample.InnerConeCos, Sample.OuterConeCos);
                    }
                }

                OutLights.Add(Sample);
            }
        }
    }

    static bool IsShadowedToPoint(const FTraceBakeContext& Context, const FVector& Origin, const FVector& End)
    {
        if (!Context.World)
        {
            return false;
        }

        FHitResult ShadowHit;
        return Context.World->LineTraceSingleByChannel(ShadowHit, Origin, End, ECC_Visibility, Context.TraceParams);
    }

    static bool IsShadowedToDirectionalLight(const FTraceBakeContext& Context, const FVector& Origin, const FVector& DirectionToLight)
    {
        return IsShadowedToPoint(Context, Origin, Origin + DirectionToLight * Context.Settings->MaxTraceDistanceCm);
    }

    static FLinearColor EvaluateEnvironmentRadiance(const FVector& Direction, const UMBGIDDGIBakeSettings* Settings)
    {
        const float SkyFactor = FMath::Clamp(static_cast<float>(Direction.Z * 0.5 + 0.5), 0.0f, 1.0f);
        return FLinearColor::LerpUsingHSV(Settings->GroundColor, Settings->SkyColor, SkyFactor) * Settings->EnvironmentIntensity;
    }

    static FLinearColor GetFallbackSurfaceAlbedo(const FTraceBakeContext& Context, const FHitResult& Hit)
    {
        // UE does not expose a cheap CPU-side evaluated material base color from an arbitrary material graph.
        // The production source here is scene geometry + scene lights; albedo is a deterministic bake setting until
        // a GPU material capture/lightmap-source path is added.
        FLinearColor Albedo = Context.Settings ? Context.Settings->FallbackAlbedo : FLinearColor(0.8f, 0.8f, 0.8f, 1.0f);

        return Albedo.GetClamped(0.0f, 1.0f);
    }

    static FVector SampleCosineHemisphereFromUniform(const FVector& Normal, float U1, float U2)
    {
        U1 = FMath::Clamp(U1, KINDA_SMALL_NUMBER, 1.0f - KINDA_SMALL_NUMBER);
        U2 = FMath::Clamp(U2, 0.0f, 1.0f);

        const float R = FMath::Sqrt(U1);
        const float Phi = 2.0f * UE_PI * U2;

        const float X = R * FMath::Cos(Phi);
        const float Y = R * FMath::Sin(Phi);
        const float Z = FMath::Sqrt(FMath::Max(0.0f, 1.0f - U1));

        const FVector N = Normal.GetSafeNormal(SMALL_NUMBER, FVector::UpVector);
        const FVector Helper = FMath::Abs(N.Z) < 0.999 ? FVector::UpVector : FVector::RightVector;
        const FVector Tangent = FVector::CrossProduct(Helper, N).GetSafeNormal(SMALL_NUMBER, FVector::ForwardVector);
        const FVector Bitangent = FVector::CrossProduct(N, Tangent).GetSafeNormal(SMALL_NUMBER, FVector::RightVector);

        return (Tangent * X + Bitangent * Y + N * Z).GetSafeNormal(SMALL_NUMBER, N);
    }

    static FVector SampleCosineHemisphere(const FVector& Normal, FRandomStream& Random)
    {
        return SampleCosineHemisphereFromUniform(Normal, Random.GetFraction(), Random.GetFraction());
    }

    static FVector SampleCosineHemisphereHammersley(const FVector& Normal, int32 SampleIndex, int32 SampleCount, int32 ScrambleSeed)
    {
        const float Count = static_cast<float>(FMath::Max(1, SampleCount));
        const float U1 = (static_cast<float>(SampleIndex) + 0.5f) / Count;
        const float Rotation = DeterministicFraction01(ScrambleSeed);
        const float U2 = FMath::Frac(RadicalInverseVanDerCorput(static_cast<uint32>(SampleIndex)) + Rotation);
        return SampleCosineHemisphereFromUniform(Normal, U1, U2);
    }

    static FVector SampleUniformSphereHammersley(int32 SampleIndex, int32 SampleCount, int32 ScrambleSeed)
    {
        const float Count = static_cast<float>(FMath::Max(1, SampleCount));
        const float U1 = (static_cast<float>(SampleIndex) + 0.5f) / Count;
        const float Rotation = DeterministicFraction01(ScrambleSeed);
        const float U2 = FMath::Frac(RadicalInverseVanDerCorput(static_cast<uint32>(SampleIndex)) + Rotation);

        const float Z = 1.0f - 2.0f * U1;
        const float R = FMath::Sqrt(FMath::Max(0.0f, 1.0f - Z * Z));
        const float Phi = 2.0f * UE_PI * U2;
        return FVector(R * FMath::Cos(Phi), R * FMath::Sin(Phi), Z).GetSafeNormal(SMALL_NUMBER, FVector::UpVector);
    }

    static FLinearColor TraceRadiance(const FTraceBakeContext& Context, const FVector& RayOrigin, const FVector& RayDirection, int32 RemainingBounces, FRandomStream& Random, float* OutDistanceCm = nullptr, bool* bOutHit = nullptr)
    {
        if (!Context.World || !Context.Settings)
        {
            return FLinearColor::Black;
        }

        FHitResult Hit;
        const bool bHit = Context.World->LineTraceSingleByChannel(
            Hit,
            RayOrigin,
            RayOrigin + RayDirection * Context.Settings->MaxTraceDistanceCm,
            ECC_Visibility,
            Context.TraceParams);

        if (OutDistanceCm)
        {
            *OutDistanceCm = bHit ? FMath::Clamp(Hit.Distance, 0.0f, Context.Settings->MaxTraceDistanceCm) : Context.Settings->MaxTraceDistanceCm;
        }
        if (bOutHit)
        {
            *bOutHit = bHit;
        }

        if (!bHit)
        {
            return EvaluateEnvironmentRadiance(RayDirection, Context.Settings);
        }

        const FVector N = Hit.ImpactNormal.GetSafeNormal(SMALL_NUMBER, FVector::UpVector);
        const FVector ShadingPoint = Hit.ImpactPoint + N * 2.0;

        // This function returns outgoing surface radiance toward the traced ray origin.
        // Therefore light terms are accumulated as incident irradiance and converted to
        // diffuse radiance with Albedo / PI. The previous code returned Albedo * Irradiance,
        // which over-brightened the bake by roughly PI and made large white blotches visible.
        FLinearColor IncidentIrradiance = FLinearColor::Black;

        // Cheap ambient sky irradiance approximation for hit surfaces. Ray misses still return
        // pure sky/ground radiance above. Keep this deliberately conservative to avoid every
        // hit surface becoming an unoccluded white emitter.
        IncidentIrradiance += EvaluateEnvironmentRadiance(N, Context.Settings) * UE_PI * 0.15f;

        for (const FStaticBakeLightSample& Light : Context.Lights)
        {
            FVector DirectionToLight = Light.DirectionToLight;
            FVector ShadowEnd = ShadingPoint + DirectionToLight * Context.Settings->MaxTraceDistanceCm;
            float LightAttenuation = 1.0f;

            if (Light.Type != EStaticBakeLightType::Directional)
            {
                const FVector ToLight = Light.Position - ShadingPoint;
                const float DistanceToLight = static_cast<float>(ToLight.Size());
                DirectionToLight = ToLight.GetSafeNormal(SMALL_NUMBER, FVector::UpVector);
                ShadowEnd = Light.Position;
                LightAttenuation = GetLocalLightAttenuation(DistanceToLight, Light.AttenuationRadius);
                LightAttenuation *= GetSpotConeAttenuation(Light, -DirectionToLight);
            }

            const float NoL = FMath::Max(0.0f, static_cast<float>(FVector::DotProduct(N, DirectionToLight)));
            if (NoL <= 0.0f || LightAttenuation <= 0.0f)
            {
                continue;
            }

            if (Context.Settings->bTraceDirectionalLightShadows)
            {
                const bool bShadowed = Light.Type == EStaticBakeLightType::Directional
                    ? IsShadowedToDirectionalLight(Context, ShadingPoint, DirectionToLight)
                    : IsShadowedToPoint(Context, ShadingPoint, ShadowEnd - DirectionToLight * 2.0f);
                if (bShadowed)
                {
                    continue;
                }
            }

            IncidentIrradiance += Light.Color * (Light.Intensity * LightAttenuation * NoL);
        }

        if (RemainingBounces > 1 && Context.BounceSamplesPerHit > 0)
        {
            FLinearColor BounceRadiance = FLinearColor::Black;
            for (int32 SampleIndex = 0; SampleIndex < Context.BounceSamplesPerHit; ++SampleIndex)
            {
                const FVector BounceDirection = SampleCosineHemisphere(N, Random);
                BounceRadiance += TraceRadiance(Context, ShadingPoint, BounceDirection, RemainingBounces - 1, Random);
            }

            // Cosine-hemisphere sampling: E = PI * average(Li).
            IncidentIrradiance += (BounceRadiance / static_cast<float>(Context.BounceSamplesPerHit)) * UE_PI;
        }

        const FLinearColor Albedo = GetFallbackSurfaceAlbedo(Context, Hit);
        return (IncidentIrradiance * Albedo) / UE_PI;
    }


    static FBakeValidationStats GatherBakeValidationStats(const UMBGIStaticDDGIAsset* Asset, const FMBGIDDGIState& State, const FIntVector& Counts)
    {
        FBakeValidationStats Stats;
        if (!Asset)
        {
            ++Stats.InvalidFloatCount;
            return Stats;
        }

        const FIntPoint IrradianceAtlasSize = Asset->GetIrradianceAtlasSize();
        const FIntPoint DistanceAtlasSize = Asset->GetDistanceAtlasSize();
        const int32 ProbeCount = Counts.X * Counts.Y * Counts.Z;

        for (int32 ProbeLinear = 0; ProbeLinear < ProbeCount; ++ProbeLinear)
        {
            const FIntPoint IrrOrigin = GetProbeTileOrigin(Asset, ProbeLinear, true);
            for (int32 Y = 0; Y < Asset->IrradianceOctSize; ++Y)
            {
                for (int32 X = 0; X < Asset->IrradianceOctSize; ++X)
                {
                    const int32 PixelIndex = (IrrOrigin.Y + 1 + Y) * IrradianceAtlasSize.X + (IrrOrigin.X + 1 + X);
                    const FLinearColor Color = ReadRGBA16FTexel(State.IrradianceData, PixelIndex);
                    ++Stats.IrradianceTexelCount;
                    if (!IsFiniteColor(Color))
                    {
                        ++Stats.InvalidFloatCount;
                        continue;
                    }

                    const float Luminance = GetColorLuminance(Color);
                    if (!FMath::IsFinite(Luminance) || Luminance < 0.0f)
                    {
                        ++Stats.InvalidFloatCount;
                        continue;
                    }

                    Stats.IrradianceLuminanceSum += static_cast<double>(Luminance);
                    Stats.MinIrradianceLuminance = FMath::Min(Stats.MinIrradianceLuminance, Luminance);
                    Stats.MaxIrradianceLuminance = FMath::Max(Stats.MaxIrradianceLuminance, Luminance);
                }
            }

            const FIntPoint DistOrigin = GetProbeTileOrigin(Asset, ProbeLinear, false);
            for (int32 Y = 0; Y < Asset->DistanceOctSize; ++Y)
            {
                for (int32 X = 0; X < Asset->DistanceOctSize; ++X)
                {
                    const int32 PixelIndex = (DistOrigin.Y + 1 + Y) * DistanceAtlasSize.X + (DistOrigin.X + 1 + X);
                    const FLinearColor Color = ReadRGBA16FTexel(State.DistanceData, PixelIndex);
                    ++Stats.DistanceTexelCount;
                    if (!IsFiniteColor(Color))
                    {
                        ++Stats.InvalidFloatCount;
                        continue;
                    }

                    if (Color.R < -KINDA_SMALL_NUMBER || Color.G < -KINDA_SMALL_NUMBER || Color.B < -KINDA_SMALL_NUMBER)
                    {
                        ++Stats.InvalidFloatCount;
                        continue;
                    }

                    Stats.DistanceMeanSum += static_cast<double>(FMath::Clamp(Color.R, 0.0f, 1.0f));
                    Stats.HitRatioSum += static_cast<double>(FMath::Clamp(Color.B, 0.0f, 1.0f));
                }
            }
        }

        if (Stats.IrradianceTexelCount == 0)
        {
            Stats.MinIrradianceLuminance = 0.0f;
        }
        return Stats;
    }

    static FString BuildBakeStatsJson(int32 StateIndex, const TCHAR* BackendName, const FIntVector& Counts, const FIntPoint& IrradianceAtlasSize, const FIntPoint& DistanceAtlasSize, const FBakeValidationStats& ValidationStats, const TArray<FBakeWorkStats>& WorkStats, double BakeSeconds, int32 LightCount, int32 IgnoredSkeletalMeshComponentCount)
    {
        int64 IrradianceSampleCount = 0;
        int64 FireflyClampCount = 0;
        int64 DistanceRayCount = 0;
        int64 DistanceHitCount = 0;
        for (const FBakeWorkStats& WorkStat : WorkStats)
        {
            IrradianceSampleCount += WorkStat.IrradianceSampleCount;
            FireflyClampCount += WorkStat.FireflyClampCount;
            DistanceRayCount += WorkStat.DistanceRayCount;
            DistanceHitCount += WorkStat.DistanceHitCount;
        }

        return FString::Printf(
            TEXT("{\n")
            TEXT("  \"stateIndex\": %d,\n")
            TEXT("  \"backend\": \"%s\",\n")
            TEXT("  \"probeCounts\": [%d, %d, %d],\n")
            TEXT("  \"probeCount\": %d,\n")
            TEXT("  \"irradianceAtlasSize\": [%d, %d],\n")
            TEXT("  \"distanceAtlasSize\": [%d, %d],\n")
            TEXT("  \"bakeSeconds\": %.3f,\n")
            TEXT("  \"sceneLightCount\": %d,\n")
            TEXT("  \"ignoredSkeletalMeshComponentCount\": %d,\n")
            TEXT("  \"irradianceSampleCount\": %lld,\n")
            TEXT("  \"fireflyClampCount\": %lld,\n")
            TEXT("  \"distanceRayCount\": %lld,\n")
            TEXT("  \"distanceHitCount\": %lld,\n")
            TEXT("  \"irradianceTexelCount\": %lld,\n")
            TEXT("  \"distanceTexelCount\": %lld,\n")
            TEXT("  \"invalidFloatCount\": %lld,\n")
            TEXT("  \"averageIrradianceLuminance\": %.6f,\n")
            TEXT("  \"minIrradianceLuminance\": %.6f,\n")
            TEXT("  \"maxIrradianceLuminance\": %.6f,\n")
            TEXT("  \"averageDistanceMean\": %.6f,\n")
            TEXT("  \"averageHitRatio\": %.6f\n")
            TEXT("}\n"),
            StateIndex,
            BackendName,
            Counts.X, Counts.Y, Counts.Z, Counts.X * Counts.Y * Counts.Z,
            IrradianceAtlasSize.X, IrradianceAtlasSize.Y,
            DistanceAtlasSize.X, DistanceAtlasSize.Y,
            BakeSeconds,
            LightCount,
            IgnoredSkeletalMeshComponentCount,
            IrradianceSampleCount,
            FireflyClampCount,
            DistanceRayCount,
            DistanceHitCount,
            ValidationStats.IrradianceTexelCount,
            ValidationStats.DistanceTexelCount,
            ValidationStats.InvalidFloatCount,
            ValidationStats.GetAverageIrradianceLuminance(),
            ValidationStats.MinIrradianceLuminance,
            ValidationStats.MaxIrradianceLuminance,
            ValidationStats.GetAverageDistanceMean(),
            ValidationStats.GetAverageHitRatio());
    }

    static uint32 ComputeStateHash(const FMBGIDDGIState& State)
    {
        uint32 Hash = 2166136261u;
        if (State.IrradianceData.Num() > 0)
        {
            Hash = FCrc::MemCrc32(State.IrradianceData.GetData(), State.IrradianceData.Num(), Hash);
        }
        if (State.DistanceData.Num() > 0)
        {
            Hash = FCrc::MemCrc32(State.DistanceData.GetData(), State.DistanceData.Num(), Hash);
        }
        return Hash;
    }


    class FEditorProbeCubeCaptureTickBakeSession
    {
    public:
        FEditorProbeCubeCaptureTickBakeSession(
            UMovableBakedGIVolumeComponent* InComponent,
            UMBGIStaticDDGIAsset* InAsset,
            UWorld* InWorld,
            UMBGIDDGIBakeSettings* InSettings,
            int32 InStateIndex,
            const FMBGIDDGIState& InPreviousState,
            const FIntVector& InCounts,
            const FIntPoint& InIrradianceAtlasSize,
            const FIntPoint& InDistanceAtlasSize,
            const FTransform& InBakedVolumeTransform,
            const TArray<FProbeBakeWorkItem>& InProbeWorkItems,
            const TArray<FVector>& InIrradianceWorldDirections,
            const TArray<FVector>& InDistanceWorldDirections,
            int32 InLightCount,
            int32 InIgnoredSkeletalMeshComponentCount,
            double InBakeStartSeconds)
            : Component(InComponent)
            , Asset(InAsset)
            , World(InWorld)
            , Settings(InSettings)
            , StateIndex(InStateIndex)
            , PreviousState(InPreviousState)
            , Counts(InCounts)
            , IrradianceAtlasSize(InIrradianceAtlasSize)
            , DistanceAtlasSize(InDistanceAtlasSize)
            , BakedVolumeTransform(InBakedVolumeTransform)
            , ProbeWorkItems(InProbeWorkItems)
            , IrradianceWorldDirections(InIrradianceWorldDirections)
            , DistanceWorldDirections(InDistanceWorldDirections)
            , LightCount(InLightCount)
            , IgnoredSkeletalMeshComponentCount(InIgnoredSkeletalMeshComponentCount)
            , BakeStartSeconds(InBakeStartSeconds)
        {
            if (Settings)
            {
                Settings->AddToRoot();
            }

            ProbeWorkStats.SetNumZeroed(ProbeWorkItems.Num());
            CaptureResolution = Settings ? FMath::Clamp(Settings->ProbeCaptureCubeResolution, 4, 16) : 8;
            ProbesPerEditorTick = Settings ? FMath::Clamp(Settings->ProbeCaptureProbesPerEditorTick, 1, 16) : 1;
            SamplesPerProbe = 1;
            MaxTraceDistance = Settings ? FMath::Max(100.0f, Settings->MaxTraceDistanceCm) : 10000.0f;
            MissDepthThreshold = Settings ? FMath::Clamp(Settings->ProbeCaptureMissDepthThresholdCm, 1000.0f, 65504.0f) : 65000.0f;
            RadianceScale = Settings ? FMath::Max(0.0f, Settings->ProbeCaptureRadianceScale) : 1.0f;
            ProgressLogStep = FMath::Max(1, ProbeWorkItems.Num() / 20);
        }

        ~FEditorProbeCubeCaptureTickBakeSession()
        {
            CleanupCaptureResources();
            if (Settings && Settings->IsRooted())
            {
                Settings->RemoveFromRoot();
            }
            Settings = nullptr;
        }

        bool Initialize(FText& OutMessage)
        {
            UWorld* WorldPtr = World.Get();
            if (!WorldPtr || !Asset.IsValid() || !Component.IsValid() || !Settings)
            {
                OutMessage = FText::FromString(TEXT("Editor Probe Cube Capture failed: invalid component/world/settings."));
                return false;
            }

            CaptureTarget = NewObject<UTextureRenderTargetCube>(GetTransientPackage(), NAME_None, RF_Transient);
            if (!CaptureTarget)
            {
                OutMessage = FText::FromString(TEXT("Editor Probe Cube Capture failed: could not allocate shared TextureRenderTargetCube."));
                return false;
            }
            CaptureTarget->AddToRoot();
            CaptureTarget->ClearColor = FLinearColor::Black;
            CaptureTarget->Init(CaptureResolution, PF_FloatRGBA);
            CaptureTarget->UpdateResourceImmediate(true);

            FActorSpawnParameters SpawnParameters;
            SpawnParameters.ObjectFlags |= RF_Transient;
            SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

            CaptureActor = WorldPtr->SpawnActor<AActor>(AActor::StaticClass(), FTransform::Identity, SpawnParameters);
            if (!CaptureActor)
            {
                OutMessage = FText::FromString(TEXT("Editor Probe Cube Capture failed: could not spawn shared transient capture actor."));
                CleanupCaptureResources();
                return false;
            }

            CaptureComponent = NewObject<USceneCaptureComponentCube>(CaptureActor, TEXT("MBGIProbeCubeCapture_TickSliced"));
            if (!CaptureComponent)
            {
                OutMessage = FText::FromString(TEXT("Editor Probe Cube Capture failed: could not allocate shared SceneCaptureComponentCube."));
                CleanupCaptureResources();
                return false;
            }

            CaptureActor->SetRootComponent(CaptureComponent);
            CaptureComponent->TextureTarget = CaptureTarget;
            CaptureComponent->CaptureSource = SCS_SceneColorSceneDepth;
            CaptureComponent->bCaptureEveryFrame = false;
            CaptureComponent->bCaptureOnMovement = false;
            CaptureComponent->bAlwaysPersistRenderingState = false;
            CaptureComponent->MaxViewDistanceOverride = MaxTraceDistance;
            CaptureComponent->ShowFlags.SetPathTracing(false);
            CaptureComponent->RegisterComponentWithWorld(WorldPtr);

            UE_LOG(LogTemp, Display,
                TEXT("MBGI Editor Probe Cube Capture RGBA: tick-sliced SceneCapture start. sharedRT=1 sharedComponent=1 immediateReadback=1 resolution=%d probesPerEditorTick=%d samples=1 PathTracing=off probes=%d."),
                CaptureResolution,
                ProbesPerEditorTick,
                ProbeWorkItems.Num());

            OutMessage = FText::FromString(FString::Printf(
                TEXT("Started tick-sliced Editor Probe Cube Capture bake: %d probes, %d probe(s)/editor tick. Output Log prints progress."),
                ProbeWorkItems.Num(),
                ProbesPerEditorTick));
            return true;
        }

        bool Tick(float DeltaTime)
        {
            if (bFinished)
            {
                return false;
            }

            if (!Asset.IsValid() || !World.IsValid() || !Component.IsValid() || !Settings || !CaptureTarget || !CaptureComponent)
            {
                FinishFailure(FText::FromString(TEXT("Editor Probe Cube Capture failed during tick: component/world/settings/capture resource became invalid.")));
                return false;
            }

            const int32 StartWorkIndex = CurrentWorkIndex;
            const int32 WorkEnd = FMath::Min(CurrentWorkIndex + ProbesPerEditorTick, ProbeWorkItems.Num());
            for (; CurrentWorkIndex < WorkEnd; ++CurrentWorkIndex)
            {
                FText ProbeError;
                if (!ProcessProbe(CurrentWorkIndex, ProbeError))
                {
                    FinishFailure(ProbeError);
                    return false;
                }
            }

            if (CurrentWorkIndex >= ProbeWorkItems.Num())
            {
                FinishSuccess();
                return false;
            }

            if (StartWorkIndex == 0 || (CurrentWorkIndex % ProgressLogStep) == 0)
            {
                UE_LOG(LogTemp, Display,
                    TEXT("MBGI Editor Probe Cube Capture RGBA: tick progress %d/%d probes. This bake is intentionally yielding to the editor between ticks."),
                    CurrentWorkIndex,
                    ProbeWorkItems.Num());
            }

            return true;
        }

    private:
        bool ProcessProbe(int32 WorkIndex, FText& OutError)
        {
            UMBGIStaticDDGIAsset* AssetPtr = Asset.Get();
            FMBGIDDGIState* State = AssetPtr ? AssetPtr->GetMutableState(StateIndex) : nullptr;
            if (!AssetPtr || !State)
            {
                OutError = FText::FromString(TEXT("Editor Probe Cube Capture failed: DDGI state disappeared."));
                return false;
            }

            const FProbeBakeWorkItem& WorkItem = ProbeWorkItems[WorkIndex];
            FBakeWorkStats& WorkStats = ProbeWorkStats[WorkItem.ProbeLinear];

            TArray<TArray<FFloat16Color>> FacePixelBuffers;
            TArray<FProbeRayDataSample> RayData;
            RayData.Reserve(CaptureResolution * CaptureResolution * 6);

            CaptureActor->SetActorLocation(WorkItem.ProbeWorld);
            CaptureComponent->SetWorldLocation(WorkItem.ProbeWorld);

            // One capture for this probe, in this editor tick. The shared target is read immediately before the next probe can overwrite it.
            CaptureComponent->CaptureScene();
            FlushRenderingCommands();

            const bool bReadSucceeded = ReadProbeCaptureCubeFaces(CaptureTarget, CaptureResolution, FacePixelBuffers);
            if (!bReadSucceeded)
            {
                OutError = FText::FromString(FString::Printf(
                    TEXT("Editor Probe Cube Capture failed: could not read cube faces for probe %d."),
                    WorkItem.ProbeLinear));
                return false;
            }

            const ECubeFace Faces[6] =
            {
                CubeFace_PosX,
                CubeFace_NegX,
                CubeFace_PosY,
                CubeFace_NegY,
                CubeFace_PosZ,
                CubeFace_NegZ
            };

            for (int32 FaceIndex = 0; FaceIndex < UE_ARRAY_COUNT(Faces); ++FaceIndex)
            {
                const ECubeFace Face = Faces[FaceIndex];
                const TArray<FFloat16Color>& FacePixels = FacePixelBuffers[FaceIndex];
                const FVector FaceForward = GetCubeFaceForward(Face);

                for (int32 Y = 0; Y < CaptureResolution; ++Y)
                {
                    for (int32 X = 0; X < CaptureResolution; ++X)
                    {
                        const int32 PixelIndex = Y * CaptureResolution + X;
                        const FLinearColor PixelColor(FacePixels[PixelIndex]);
                        const FVector WorldDirection = GetCubeFacePixelDirection(Face, X, Y, CaptureResolution);

                        FLinearColor Radiance(PixelColor.R, PixelColor.G, PixelColor.B, 1.0f);
                        Radiance *= RadianceScale;

                        bool bFireflyClamped = false;
                        Radiance = ClampFireflyRadiance(Radiance, Settings->FireflyLuminanceClamp, bFireflyClamped);
                        if (bFireflyClamped)
                        {
                            ++WorkStats.FireflyClampCount;
                        }

                        float DepthCm = PixelColor.A;
                        const bool bValidDepth = FMath::IsFinite(DepthCm) && DepthCm > SMALL_NUMBER && DepthCm < MissDepthThreshold;
                        bool bHit = bValidDepth;
                        float DistanceCm = bHit ? DepthCm : MaxTraceDistance;

                        if (bHit && Settings->bProbeCaptureCorrectViewDepthToRayDistance)
                        {
                            const float ViewDotRay = FMath::Max(0.001f, static_cast<float>(FVector::DotProduct(WorldDirection, FaceForward)));
                            DistanceCm = DepthCm / ViewDotRay;
                        }

                        if (!FMath::IsFinite(DistanceCm) || DistanceCm <= 0.0f || DistanceCm >= MaxTraceDistance)
                        {
                            bHit = false;
                            DistanceCm = MaxTraceDistance;
                        }

                        FProbeRayDataSample Sample;
                        Sample.WorldDirection = WorldDirection;
                        Sample.Radiance = Radiance.GetClamped(0.0f, Settings->IrradianceClamp);
                        const float NormalizedDistance = FMath::Clamp(DistanceCm / MaxTraceDistance, 0.0f, 1.0f);
                        Sample.NormalizedDistance = NormalizedDistance;
                        Sample.NormalizedDistanceSquared = NormalizedDistance * NormalizedDistance;
                        Sample.HitRatio = bHit ? 1.0f : 0.0f;
                        RayData.Add(Sample);

                        ++WorkStats.IrradianceSampleCount;
                        ++WorkStats.DistanceRayCount;
                        if (bHit)
                        {
                            ++WorkStats.DistanceHitCount;
                        }
                    }
                }
            }

            UpdateProbeFromRayData(State, WorkItem, RayData, WorkStats);
            return true;
        }

        void UpdateProbeFromRayData(FMBGIDDGIState* State, const FProbeBakeWorkItem& WorkItem, const TArray<FProbeRayDataSample>& RayData, FBakeWorkStats& WorkStats)
        {
            UMBGIStaticDDGIAsset* AssetPtr = Asset.Get();
            if (!AssetPtr || !State || !Settings)
            {
                return;
            }

            const FIntPoint IrrOrigin = WorkItem.IrradianceTileOrigin;
            for (int32 Y = 0; Y < AssetPtr->IrradianceOctSize; ++Y)
            {
                for (int32 X = 0; X < AssetPtr->IrradianceOctSize; ++X)
                {
                    const FVector& WorldDirection = IrradianceWorldDirections[Y * AssetPtr->IrradianceOctSize + X];
                    FLinearColor WeightedRadiance = FLinearColor::Black;
                    float WeightSum = 0.0f;

                    for (const FProbeRayDataSample& Sample : RayData)
                    {
                        const float NoD = FMath::Max(0.0f, static_cast<float>(FVector::DotProduct(WorldDirection, Sample.WorldDirection)));
                        if (NoD <= 0.0f)
                        {
                            continue;
                        }

                        const float Weight = FMath::Pow(NoD, 1.5f);
                        WeightedRadiance += Sample.Radiance * Weight;
                        WeightSum += Weight;
                    }

                    FLinearColor Irradiance = WeightSum > SMALL_NUMBER
                        ? (WeightedRadiance / WeightSum) * UE_PI
                        : FLinearColor::Black;

                    bool bIrradianceClamped = false;
                    Irradiance = ClampFireflyRadiance(Irradiance, Settings->IrradianceClamp, bIrradianceClamped);
                    if (bIrradianceClamped)
                    {
                        ++WorkStats.FireflyClampCount;
                    }

                    const int32 PixelX = IrrOrigin.X + 1 + X;
                    const int32 PixelY = IrrOrigin.Y + 1 + Y;
                    const int32 PixelIndex = PixelY * IrradianceAtlasSize.X + PixelX;
                    WriteRGBA16FTexel(State->IrradianceData, PixelIndex, Irradiance.GetClamped(0.0f, Settings->IrradianceClamp));
                }
            }

            CopyTileBorders(State->IrradianceData, IrradianceAtlasSize, IrrOrigin, AssetPtr->IrradianceOctSize);
            FilterIrradianceProbeTile(
                State->IrradianceData,
                IrradianceAtlasSize,
                IrrOrigin,
                AssetPtr->IrradianceOctSize,
                Settings->IrradianceAngularFilterPasses,
                Settings->IrradianceAngularFilterStrength,
                Settings->IrradianceClamp);

            const FIntPoint DistOrigin = WorkItem.DistanceTileOrigin;
            for (int32 Y = 0; Y < AssetPtr->DistanceOctSize; ++Y)
            {
                for (int32 X = 0; X < AssetPtr->DistanceOctSize; ++X)
                {
                    const FVector& WorldDirection = DistanceWorldDirections[Y * AssetPtr->DistanceOctSize + X];
                    float MeanSum = 0.0f;
                    float MeanSqSum = 0.0f;
                    float HitSum = 0.0f;
                    float WeightSum = 0.0f;

                    for (const FProbeRayDataSample& Sample : RayData)
                    {
                        const float NoD = FMath::Max(0.0f, static_cast<float>(FVector::DotProduct(WorldDirection, Sample.WorldDirection)));
                        if (NoD <= 0.0f)
                        {
                            continue;
                        }

                        const float Weight = FMath::Pow(NoD, 8.0f);
                        MeanSum += Sample.NormalizedDistance * Weight;
                        MeanSqSum += Sample.NormalizedDistanceSquared * Weight;
                        HitSum += Sample.HitRatio * Weight;
                        WeightSum += Weight;
                    }

                    const float InvWeight = WeightSum > SMALL_NUMBER ? 1.0f / WeightSum : 0.0f;
                    const float Mean = WeightSum > SMALL_NUMBER ? MeanSum * InvWeight : 1.0f;
                    const float MeanSq = WeightSum > SMALL_NUMBER ? MeanSqSum * InvWeight : 1.0f;
                    const float HitRatio = WeightSum > SMALL_NUMBER ? HitSum * InvWeight : 0.0f;

                    const int32 PixelX = DistOrigin.X + 1 + X;
                    const int32 PixelY = DistOrigin.Y + 1 + Y;
                    const int32 PixelIndex = PixelY * DistanceAtlasSize.X + PixelX;
                    WriteRGBA16FTexel(State->DistanceData, PixelIndex, FLinearColor(Mean, MeanSq, HitRatio, 1.0f));
                }
            }

            CopyTileBorders(State->DistanceData, DistanceAtlasSize, DistOrigin, AssetPtr->DistanceOctSize);
        }

        void FinishSuccess()
        {
            UMBGIStaticDDGIAsset* AssetPtr = Asset.Get();
            UMovableBakedGIVolumeComponent* ComponentPtr = Component.Get();
            FMBGIDDGIState* State = AssetPtr ? AssetPtr->GetMutableState(StateIndex) : nullptr;
            if (!AssetPtr || !State || !Settings)
            {
                FinishFailure(FText::FromString(TEXT("Editor Probe Cube Capture failed while finalizing: DDGI asset/state disappeared.")));
                return;
            }

            const FBakeValidationStats ValidationStats = GatherBakeValidationStats(AssetPtr, *State, Counts);
            if (Settings->bValidateBakeOutput && !ValidationStats.IsValid())
            {
                *State = PreviousState;
                AssetPtr->UpdateCombinedDataHash();
                UE_LOG(LogTemp, Error,
                    TEXT("MBGI tick-sliced Editor Probe Cube Capture rejected: validation failed with %lld invalid value(s). Previous state restored."),
                    ValidationStats.InvalidFloatCount);
                CleanupCaptureResources();
                bFinished = true;
                return;
            }

            int64 IrradianceSampleCount = 0;
            int64 FireflyClampCount = 0;
            int64 DistanceRayCount = 0;
            int64 DistanceHitCount = 0;
            for (const FBakeWorkStats& WorkStat : ProbeWorkStats)
            {
                IrradianceSampleCount += WorkStat.IrradianceSampleCount;
                FireflyClampCount += WorkStat.FireflyClampCount;
                DistanceRayCount += WorkStat.DistanceRayCount;
                DistanceHitCount += WorkStat.DistanceHitCount;
            }

            State->BakeGuid = FGuid::NewGuid();
            State->BakeTime = FDateTime::UtcNow();
            State->BakedVolumeTransform = BakedVolumeTransform;
            State->RaysPerProbe = CaptureResolution * CaptureResolution * 6 * SamplesPerProbe;
            State->BounceCount = Settings->BounceCount;
            State->RandomSeed = Settings->RandomSeed;
            State->DataHash = ComputeStateHash(*State);
            AssetPtr->UpdateCombinedDataHash();
            AssetPtr->MarkPackageDirty();

            if (ComponentPtr)
            {
                ComponentPtr->NotifyBakeCompleted(StateIndex);
            }

            const double BakeSeconds = FPlatformTime::Seconds() - BakeStartSeconds;
            if (Settings->bLogBakeStats)
            {
                UE_LOG(LogTemp, Display,
                    TEXT("MBGI Static DDGI Bake Stats: state=%d backend=Editor Raster Probe Cube Capture RGBA Tick-Sliced probes=%d cpuMode=editor tick-sliced seconds=%.3f lights=%d ignoredSkeletal=%d irradianceSamples=%lld fireflyClamps=%lld distanceRays=%lld distanceHits=%lld avgIrrLum=%.6f minIrrLum=%.6f maxIrrLum=%.6f avgHitRatio=%.4f invalid=%lld"),
                    StateIndex,
                    ProbeWorkItems.Num(),
                    BakeSeconds,
                    LightCount,
                    IgnoredSkeletalMeshComponentCount,
                    IrradianceSampleCount,
                    FireflyClampCount,
                    DistanceRayCount,
                    DistanceHitCount,
                    ValidationStats.GetAverageIrradianceLuminance(),
                    ValidationStats.MinIrradianceLuminance,
                    ValidationStats.MaxIrradianceLuminance,
                    ValidationStats.GetAverageHitRatio(),
                    ValidationStats.InvalidFloatCount);
            }

            if (Settings->bWriteBakeStatsJson)
            {
                const FString Json = BuildBakeStatsJson(
                    StateIndex,
                    TEXT("Editor Raster Probe Cube Capture RGBA Tick-Sliced"),
                    Counts,
                    IrradianceAtlasSize,
                    DistanceAtlasSize,
                    ValidationStats,
                    ProbeWorkStats,
                    BakeSeconds,
                    LightCount,
                    IgnoredSkeletalMeshComponentCount);

                const FString StatsDirectory = FPaths::ProjectSavedDir() / TEXT("MovableBakedGI");
                IFileManager::Get().MakeDirectory(*StatsDirectory, true);
                const FString AssetName = AssetPtr->GetName().Replace(TEXT("/"), TEXT("_"));
                const FString StatsFilename = StatsDirectory / FString::Printf(TEXT("%s_State_%02d_BakeStats.json"), *AssetName, StateIndex);
                FFileHelper::SaveStringToFile(Json, *StatsFilename);
            }

            UE_LOG(LogTemp, Display,
                TEXT("MBGI Editor Probe Cube Capture RGBA Tick-Sliced: completed %d probes. Capture work was split across editor ticks instead of one blocking frame."),
                ProbeWorkItems.Num());

            CleanupCaptureResources();
            bFinished = true;
        }

        void FinishFailure(const FText& Error)
        {
            if (UMBGIStaticDDGIAsset* AssetPtr = Asset.Get())
            {
                if (FMBGIDDGIState* State = AssetPtr->GetMutableState(StateIndex))
                {
                    *State = PreviousState;
                    AssetPtr->UpdateCombinedDataHash();
                    AssetPtr->MarkPackageDirty();
                }
            }

            UE_LOG(LogTemp, Error, TEXT("MBGI Editor Probe Cube Capture RGBA Tick-Sliced failed: %s"), *Error.ToString());
            CleanupCaptureResources();
            bFinished = true;
        }

        void CleanupCaptureResources()
        {
            if (CaptureComponent)
            {
                CaptureComponent->TextureTarget = nullptr;
                if (CaptureComponent->IsRegistered())
                {
                    CaptureComponent->UnregisterComponent();
                }
                CaptureComponent = nullptr;
            }

            if (IsValid(CaptureActor))
            {
                CaptureActor->Destroy();
                CaptureActor = nullptr;
            }

            if (CaptureTarget)
            {
                CaptureTarget->ReleaseResource();
                if (CaptureTarget->IsRooted())
                {
                    CaptureTarget->RemoveFromRoot();
                }
                CaptureTarget = nullptr;
            }

            FlushRenderingCommands();
        }

    private:
        TWeakObjectPtr<UMovableBakedGIVolumeComponent> Component;
        TWeakObjectPtr<UMBGIStaticDDGIAsset> Asset;
        TWeakObjectPtr<UWorld> World;
        UMBGIDDGIBakeSettings* Settings = nullptr;

        int32 StateIndex = INDEX_NONE;
        FMBGIDDGIState PreviousState;
        FIntVector Counts = FIntVector(0, 0, 0);
        FIntPoint IrradianceAtlasSize = FIntPoint::ZeroValue;
        FIntPoint DistanceAtlasSize = FIntPoint::ZeroValue;
        FTransform BakedVolumeTransform = FTransform::Identity;
        TArray<FProbeBakeWorkItem> ProbeWorkItems;
        TArray<FVector> IrradianceWorldDirections;
        TArray<FVector> DistanceWorldDirections;
        TArray<FBakeWorkStats> ProbeWorkStats;

        int32 LightCount = 0;
        int32 IgnoredSkeletalMeshComponentCount = 0;
        double BakeStartSeconds = 0.0;
        int32 CurrentWorkIndex = 0;
        int32 CaptureResolution = 8;
        int32 SamplesPerProbe = 1;
        int32 ProbesPerEditorTick = 1;
        int32 ProgressLogStep = 1;
        float MaxTraceDistance = 10000.0f;
        float MissDepthThreshold = 65000.0f;
        float RadianceScale = 1.0f;
        bool bFinished = false;

        UTextureRenderTargetCube* CaptureTarget = nullptr;
        AActor* CaptureActor = nullptr;
        USceneCaptureComponentCube* CaptureComponent = nullptr;
    };

    static TSharedPtr<FEditorProbeCubeCaptureTickBakeSession> GActiveProbeCubeCaptureTickBakeSession;

    static bool StartProbeCubeCaptureTickBakeSession(
        UMovableBakedGIVolumeComponent* Component,
        UMBGIStaticDDGIAsset* Asset,
        UWorld* World,
        const UMBGIDDGIBakeSettings* Settings,
        int32 StateIndex,
        const FMBGIDDGIState& PreviousState,
        const FIntVector& Counts,
        const FIntPoint& IrradianceAtlasSize,
        const FIntPoint& DistanceAtlasSize,
        const FTransform& BakedVolumeTransform,
        const TArray<FProbeBakeWorkItem>& ProbeWorkItems,
        const TArray<FVector>& IrradianceWorldDirections,
        const TArray<FVector>& DistanceWorldDirections,
        int32 LightCount,
        int32 IgnoredSkeletalMeshComponentCount,
        double BakeStartSeconds,
        FText& OutMessage)
    {
        if (GActiveProbeCubeCaptureTickBakeSession.IsValid())
        {
            OutMessage = FText::FromString(TEXT("Editor Probe Cube Capture bake is already running. Wait until it finishes before starting another bake."));
            return false;
        }

        UMBGIDDGIBakeSettings* SettingsCopy = Settings ? DuplicateObject<UMBGIDDGIBakeSettings>(Settings, GetTransientPackage()) : NewObject<UMBGIDDGIBakeSettings>(GetTransientPackage());
        if (!SettingsCopy)
        {
            OutMessage = FText::FromString(TEXT("Editor Probe Cube Capture failed: could not duplicate bake settings for tick-sliced bake."));
            return false;
        }

        TSharedPtr<FEditorProbeCubeCaptureTickBakeSession> Session = MakeShared<FEditorProbeCubeCaptureTickBakeSession>(
            Component,
            Asset,
            World,
            SettingsCopy,
            StateIndex,
            PreviousState,
            Counts,
            IrradianceAtlasSize,
            DistanceAtlasSize,
            BakedVolumeTransform,
            ProbeWorkItems,
            IrradianceWorldDirections,
            DistanceWorldDirections,
            LightCount,
            IgnoredSkeletalMeshComponentCount,
            BakeStartSeconds);

        if (!Session->Initialize(OutMessage))
        {
            Session.Reset();
            return false;
        }

        GActiveProbeCubeCaptureTickBakeSession = Session;
        FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateLambda([](float DeltaTime) -> bool
        {
            if (!GActiveProbeCubeCaptureTickBakeSession.IsValid())
            {
                return false;
            }

            const bool bContinue = GActiveProbeCubeCaptureTickBakeSession->Tick(DeltaTime);
            if (!bContinue)
            {
                GActiveProbeCubeCaptureTickBakeSession.Reset();
            }
            return bContinue;
        }), 0.0f);

        return true;
    }
}

bool FMovableBakedGIVolumeBaker::BakeState(UMovableBakedGIVolumeComponent* Component, int32 StateIndex, const UMBGIDDGIBakeSettings* BakeSettings, FText& OutMessage)
{
    if (!Component)
    {
        OutMessage = FText::FromString(TEXT("No DDGI component selected."));
        return false;
    }

    UMBGIStaticDDGIAsset* Asset = Component->DDGIAsset;
    if (!Asset)
    {
        OutMessage = FText::FromString(TEXT("Assign one UMBGIStaticDDGIAsset before baking. The rewrite does not generate loose texture assets."));
        return false;
    }

    UWorld* World = Component->GetWorld();
    if (!World)
    {
        OutMessage = FText::FromString(TEXT("No editor world found for DDGI bake."));
        return false;
    }

    UMBGIDDGIBakeSettings* DefaultSettings = BakeSettings ? nullptr : NewObject<UMBGIDDGIBakeSettings>(GetTransientPackage());
    const UMBGIDDGIBakeSettings* Settings = BakeSettings ? BakeSettings : DefaultSettings;

    if (Settings && Settings->BakeBackend == EMBGIDDGIBakeBackend::GpuSceneCapture)
    {
        OutMessage = FText::FromString(TEXT("Deprecated GPU Scene Capture bake has been removed from the active Phase-A path. It is not a valid GI source and will not run. Select CPU Reference Scene Trace or wait for the UE 5.4-validated Editor DXR adapter."));
        return false;
    }

    const double BakeStartSeconds = FPlatformTime::Seconds();

    Asset->Modify();
    StateIndex = Asset->EnsureState(StateIndex, FName(*FString::Printf(TEXT("State_%02d"), FMath::Max(0, StateIndex))));
    FMBGIDDGIState* State = Asset->GetMutableState(StateIndex);
    if (!State)
    {
        OutMessage = FText::FromString(TEXT("Failed to create DDGI state."));
        return false;
    }

    const FMBGIDDGIState PreviousState = *State;

    Asset->AssetVersion = MBGI_STATIC_DDGI_ASSET_VERSION;
    Asset->MaxTraceDistanceCm = Settings->MaxTraceDistanceCm;
    Asset->VolumeLocalExtent = Asset->VolumeLocalExtent.ComponentMax(FVector(1.0, 1.0, 1.0));
    Asset->BakeSettingsHash = Settings->ComputeSettingsHash();

    const FIntVector Counts(FMath::Max(1, Asset->ProbeCounts.X), FMath::Max(1, Asset->ProbeCounts.Y), FMath::Max(1, Asset->ProbeCounts.Z));
    const int32 ProbeCount = Counts.X * Counts.Y * Counts.Z;
    const FIntPoint IrradianceAtlasSize = Asset->GetIrradianceAtlasSize();
    const FIntPoint DistanceAtlasSize = Asset->GetDistanceAtlasSize();

    State->IrradianceData.SetNumZeroed(IrradianceAtlasSize.X * IrradianceAtlasSize.Y * MBGI_RGBA16F_BYTES_PER_TEXEL);
    State->DistanceData.SetNumZeroed(DistanceAtlasSize.X * DistanceAtlasSize.Y * MBGI_RGBA16F_BYTES_PER_TEXEL);

    MBGIStaticDDGIBaker::FTraceBakeContext BakeContext;
    BakeContext.World = World;
    BakeContext.Settings = Settings;
    BakeContext.Component = Component;
    BakeContext.TraceParams = FCollisionQueryParams(SCENE_QUERY_STAT(MBGIStaticDDGIBakeTrace), true);
    BakeContext.TraceParams.bReturnPhysicalMaterial = false;
    BakeContext.TraceParams.bTraceComplex = true;
    BakeContext.IrradianceSamplesPerTexel = FMath::Clamp(Settings->RaysPerProbe / FMath::Max(1, Asset->IrradianceOctSize * Asset->IrradianceOctSize), 1, 64);
    BakeContext.BounceSamplesPerHit = FMath::Clamp(Settings->RaysPerProbe / FMath::Max(1, Asset->IrradianceOctSize * Asset->IrradianceOctSize * 2), 1, 8);
    if (const AActor* Owner = Component->GetOwner())
    {
        BakeContext.TraceParams.AddIgnoredActor(Owner);
    }
    BakeContext.IgnoredSkeletalMeshComponentCount = MBGIStaticDDGIBaker::AddIgnoredSkeletalMeshComponents(World, BakeContext.TraceParams);
    MBGIStaticDDGIBaker::CollectSceneLights(World, BakeContext.Lights, Settings);

    const FTransform ComponentTransform = Component->GetComponentTransform();
    const FVector Extent = Asset->VolumeLocalExtent;

    TArray<MBGIStaticDDGIBaker::FProbeBakeWorkItem> ProbeWorkItems;
    ProbeWorkItems.SetNumUninitialized(ProbeCount);

    for (int32 ProbeZ = 0; ProbeZ < Counts.Z; ++ProbeZ)
    {
        for (int32 ProbeY = 0; ProbeY < Counts.Y; ++ProbeY)
        {
            for (int32 ProbeX = 0; ProbeX < Counts.X; ++ProbeX)
            {
                const int32 ProbeLinear = ProbeX + ProbeY * Counts.X + ProbeZ * Counts.X * Counts.Y;
                const FVector ProbeAlpha(
                    Counts.X > 1 ? static_cast<double>(ProbeX) / static_cast<double>(Counts.X - 1) : 0.5,
                    Counts.Y > 1 ? static_cast<double>(ProbeY) / static_cast<double>(Counts.Y - 1) : 0.5,
                    Counts.Z > 1 ? static_cast<double>(ProbeZ) / static_cast<double>(Counts.Z - 1) : 0.5);

                const FVector LocalProbe(
                    FMath::Lerp(-Extent.X, Extent.X, ProbeAlpha.X),
                    FMath::Lerp(-Extent.Y, Extent.Y, ProbeAlpha.Y),
                    FMath::Lerp(-Extent.Z, Extent.Z, ProbeAlpha.Z));

                MBGIStaticDDGIBaker::FProbeBakeWorkItem& WorkItem = ProbeWorkItems[ProbeLinear];
                WorkItem.ProbeLinear = ProbeLinear;
                WorkItem.ProbeWorld = ComponentTransform.TransformPosition(LocalProbe);
                WorkItem.IrradianceTileOrigin = MBGIStaticDDGIBaker::GetProbeTileOrigin(Asset, ProbeLinear, true);
                WorkItem.DistanceTileOrigin = MBGIStaticDDGIBaker::GetProbeTileOrigin(Asset, ProbeLinear, false);
            }
        }
    }

    auto BuildDirectionTable = [&](int32 OctSize)
    {
        TArray<FVector> Directions;
        Directions.SetNumUninitialized(OctSize * OctSize);
        for (int32 Y = 0; Y < OctSize; ++Y)
        {
            for (int32 X = 0; X < OctSize; ++X)
            {
                const FVector2D OctUV(
                    OctSize > 1 ? static_cast<double>(X) / static_cast<double>(OctSize - 1) : 0.5,
                    OctSize > 1 ? static_cast<double>(Y) / static_cast<double>(OctSize - 1) : 0.5);
                const FVector LocalDirection = MBGIStaticDDGIBaker::OctaDecode(OctUV);
                Directions[Y * OctSize + X] = ComponentTransform.TransformVectorNoScale(LocalDirection).GetSafeNormal(SMALL_NUMBER, FVector::UpVector);
            }
        }
        return Directions;
    };

    const TArray<FVector> IrradianceWorldDirections = BuildDirectionTable(Asset->IrradianceOctSize);
    const TArray<FVector> DistanceWorldDirections = BuildDirectionTable(Asset->DistanceOctSize);

    TArray<MBGIStaticDDGIBaker::FBakeWorkStats> ProbeWorkStats;
    ProbeWorkStats.SetNumZeroed(ProbeCount);

    const bool bUseParallelCpuBake = Settings->BakeBackend == EMBGIDDGIBakeBackend::CpuSceneTrace
        && Settings->bParallelCpuBake
        && ProbeCount >= FMath::Max(1, Settings->ParallelProbeThreshold);

    auto UpdateProbeFromRayData = [&](const MBGIStaticDDGIBaker::FProbeBakeWorkItem& WorkItem, const TArray<MBGIStaticDDGIBaker::FProbeRayDataSample>& RayData, MBGIStaticDDGIBaker::FBakeWorkStats& WorkStats)
    {
        // Irradiance update: RTXGI-style two-stage update. RayData is noisy and directional;
        // atlas texels receive a normalized angular reconstruction, not raw ray values. For a
        // constant radiance field this produces PI * L irradiance, matching diffuse Lambert use
        // in the runtime shader without exposing the Hammersley star pattern.
        const FIntPoint IrrOrigin = WorkItem.IrradianceTileOrigin;
        for (int32 Y = 0; Y < Asset->IrradianceOctSize; ++Y)
        {
            for (int32 X = 0; X < Asset->IrradianceOctSize; ++X)
            {
                const FVector& WorldDirection = IrradianceWorldDirections[Y * Asset->IrradianceOctSize + X];
                FLinearColor WeightedRadiance = FLinearColor::Black;
                float WeightSum = 0.0f;

                for (const MBGIStaticDDGIBaker::FProbeRayDataSample& Sample : RayData)
                {
                    const float NoD = FMath::Max(0.0f, static_cast<float>(FVector::DotProduct(WorldDirection, Sample.WorldDirection)));
                    if (NoD <= 0.0f)
                    {
                        continue;
                    }

                    // A broad, normalized cosine kernel is intentionally used here. The previous
                    // pure Monte Carlo integral was mathematically unbiased but made individual
                    // low-discrepancy ray spokes visible in small octa tiles. RTXGI-style probe
                    // updates reconstruct smooth directional probe values from the ray-data buffer.
                    const float Weight = FMath::Pow(NoD, 1.5f);
                    WeightedRadiance += Sample.Radiance * Weight;
                    WeightSum += Weight;
                }

                FLinearColor Irradiance = WeightSum > SMALL_NUMBER
                    ? (WeightedRadiance / WeightSum) * UE_PI
                    : FLinearColor::Black;

                bool bIrradianceClamped = false;
                Irradiance = MBGIStaticDDGIBaker::ClampFireflyRadiance(Irradiance, Settings->IrradianceClamp, bIrradianceClamped);
                if (bIrradianceClamped)
                {
                    ++WorkStats.FireflyClampCount;
                }

                const int32 PixelX = IrrOrigin.X + 1 + X;
                const int32 PixelY = IrrOrigin.Y + 1 + Y;
                const int32 PixelIndex = PixelY * IrradianceAtlasSize.X + PixelX;
                MBGIStaticDDGIBaker::WriteRGBA16FTexel(State->IrradianceData, PixelIndex, Irradiance.GetClamped(0.0f, Settings->IrradianceClamp));
            }
        }

        MBGIStaticDDGIBaker::CopyTileBorders(State->IrradianceData, IrradianceAtlasSize, IrrOrigin, Asset->IrradianceOctSize);
        MBGIStaticDDGIBaker::FilterIrradianceProbeTile(
            State->IrradianceData,
            IrradianceAtlasSize,
            IrrOrigin,
            Asset->IrradianceOctSize,
            Settings->IrradianceAngularFilterPasses,
            Settings->IrradianceAngularFilterStrength,
            Settings->IrradianceClamp);

        // Distance update: reuse the same ray-data buffer to build distance moments. This avoids
        // the old one-ray-per-distance-texel pattern, which could also imprint an angular star in
        // the visibility term. Directional moments stay sharper than irradiance but are still
        // reconstructed from many rays.
        const FIntPoint DistOrigin = WorkItem.DistanceTileOrigin;
        for (int32 Y = 0; Y < Asset->DistanceOctSize; ++Y)
        {
            for (int32 X = 0; X < Asset->DistanceOctSize; ++X)
            {
                const FVector& WorldDirection = DistanceWorldDirections[Y * Asset->DistanceOctSize + X];
                float MeanSum = 0.0f;
                float MeanSqSum = 0.0f;
                float HitSum = 0.0f;
                float WeightSum = 0.0f;

                for (const MBGIStaticDDGIBaker::FProbeRayDataSample& Sample : RayData)
                {
                    const float NoD = FMath::Max(0.0f, static_cast<float>(FVector::DotProduct(WorldDirection, Sample.WorldDirection)));
                    if (NoD <= 0.0f)
                    {
                        continue;
                    }

                    const float Weight = FMath::Pow(NoD, 8.0f);
                    MeanSum += Sample.NormalizedDistance * Weight;
                    MeanSqSum += Sample.NormalizedDistanceSquared * Weight;
                    HitSum += Sample.HitRatio * Weight;
                    WeightSum += Weight;
                }

                const float InvWeight = WeightSum > SMALL_NUMBER ? 1.0f / WeightSum : 0.0f;
                const float Mean = WeightSum > SMALL_NUMBER ? MeanSum * InvWeight : 1.0f;
                const float MeanSq = WeightSum > SMALL_NUMBER ? MeanSqSum * InvWeight : 1.0f;
                const float HitRatio = WeightSum > SMALL_NUMBER ? HitSum * InvWeight : 0.0f;

                const int32 PixelX = DistOrigin.X + 1 + X;
                const int32 PixelY = DistOrigin.Y + 1 + Y;
                const int32 PixelIndex = PixelY * DistanceAtlasSize.X + PixelX;
                MBGIStaticDDGIBaker::WriteRGBA16FTexel(State->DistanceData, PixelIndex, FLinearColor(Mean, MeanSq, HitRatio, 1.0f));
            }
        }

        MBGIStaticDDGIBaker::CopyTileBorders(State->DistanceData, DistanceAtlasSize, DistOrigin, Asset->DistanceOctSize);
    };


    auto BakeCpuProbeRayData = [&]()
    {
        auto BakeProbe = [&](int32 WorkIndex)
        {
            const MBGIStaticDDGIBaker::FProbeBakeWorkItem& WorkItem = ProbeWorkItems[WorkIndex];
            MBGIStaticDDGIBaker::FBakeWorkStats& WorkStats = ProbeWorkStats[WorkItem.ProbeLinear];

            MBGIStaticDDGIBaker::FTraceBakeContext ThreadContext = BakeContext;
            ThreadContext.TraceParams = BakeContext.TraceParams;

            const int32 ProbeRayCount = FMath::Clamp(Settings->RaysPerProbe, FMath::Max(64, Asset->IrradianceOctSize * Asset->IrradianceOctSize * 2), 4096);
            const int32 ProbeSeed = MBGIStaticDDGIBaker::MakeDeterministicSampleSeed(Settings->RandomSeed, WorkItem.ProbeLinear, 0, 0, 0);
            const float MaxTraceDistance = FMath::Max(100.0f, Settings->MaxTraceDistanceCm);

            TArray<MBGIStaticDDGIBaker::FProbeRayDataSample> RayData;
            RayData.Reserve(ProbeRayCount);

            for (int32 SampleIndex = 0; SampleIndex < ProbeRayCount; ++SampleIndex)
            {
                const FVector LocalSampleDirection = MBGIStaticDDGIBaker::SampleUniformSphereHammersley(SampleIndex, ProbeRayCount, ProbeSeed);
                const FVector SampleWorldDirection = ComponentTransform.TransformVectorNoScale(LocalSampleDirection).GetSafeNormal(SMALL_NUMBER, FVector::UpVector);
                const int32 SampleSeed = MBGIStaticDDGIBaker::MakeDeterministicSampleSeed(Settings->RandomSeed, WorkItem.ProbeLinear, SampleIndex, 0, 1);
                FRandomStream SampleRandom(SampleSeed);

                float DistanceCm = MaxTraceDistance;
                bool bHit = false;
                FLinearColor Radiance = MBGIStaticDDGIBaker::TraceRadiance(
                    ThreadContext,
                    WorkItem.ProbeWorld,
                    SampleWorldDirection,
                    FMath::Max(1, Settings->BounceCount),
                    SampleRandom,
                    &DistanceCm,
                    &bHit);

                bool bFireflyClamped = false;
                Radiance = MBGIStaticDDGIBaker::ClampFireflyRadiance(Radiance, Settings->FireflyLuminanceClamp, bFireflyClamped);
                if (bFireflyClamped)
                {
                    ++WorkStats.FireflyClampCount;
                }

                MBGIStaticDDGIBaker::FProbeRayDataSample Sample;
                Sample.WorldDirection = SampleWorldDirection;
                Sample.Radiance = Radiance;
                const float NormalizedDistance = FMath::Clamp(DistanceCm / MaxTraceDistance, 0.0f, 1.0f);
                Sample.NormalizedDistance = NormalizedDistance;
                Sample.NormalizedDistanceSquared = NormalizedDistance * NormalizedDistance;
                Sample.HitRatio = bHit ? 1.0f : 0.0f;
                RayData.Add(Sample);

                ++WorkStats.IrradianceSampleCount;
                ++WorkStats.DistanceRayCount;
                if (bHit)
                {
                    ++WorkStats.DistanceHitCount;
                }
            }

            UpdateProbeFromRayData(WorkItem, RayData, WorkStats);
        };

        if (bUseParallelCpuBake)
        {
            ParallelFor(ProbeWorkItems.Num(), BakeProbe);
        }
        else
        {
            for (int32 WorkIndex = 0; WorkIndex < ProbeWorkItems.Num(); ++WorkIndex)
            {
                BakeProbe(WorkIndex);
            }
        }
    };

    auto BakeProbeCubeCaptureRayData = [&]() -> bool
    {
        if (!World)
        {
            OutMessage = FText::FromString(TEXT("Editor Probe Cube Capture failed: missing World."));
            return false;
        }

        const int32 CaptureResolution = FMath::Clamp(Settings->ProbeCaptureCubeResolution, 4, 16);
        // UE 5.4 D3D12 descriptor heaps OOM when PathTracing is enabled on SceneCaptureCube,
        // even with one reused component and no persistent ViewState. This safe backend is raster SceneCapture only.
        const int32 RequestedSamplesPerProbe = FMath::Clamp(Settings->ProbeCaptureSamplesPerProbe, 1, 4);
        const int32 SamplesPerProbe = 1;
        const bool bUsePathTracing = false;
        const float MaxTraceDistance = FMath::Max(100.0f, Settings->MaxTraceDistanceCm);
        const float MissDepthThreshold = FMath::Clamp(Settings->ProbeCaptureMissDepthThresholdCm, 1000.0f, 65504.0f);
        const float RadianceScale = FMath::Max(0.0f, Settings->ProbeCaptureRadianceScale);

        UTextureRenderTargetCube* CaptureTarget = NewObject<UTextureRenderTargetCube>(GetTransientPackage(), NAME_None, RF_Transient);
        if (!CaptureTarget)
        {
            OutMessage = FText::FromString(TEXT("Editor Probe Cube Capture failed: could not allocate TextureRenderTargetCube."));
            return false;
        }

        // Keep exactly one small cube render target and one SceneCaptureCube component for the entire bake.
        // CaptureScene() overwrites this shared target for the current probe; all six faces are read back
        // immediately before the capture actor is moved to the next probe. This avoids per-probe RT/component
        // allocation and avoids descriptor heap churn. PathTracing is intentionally disabled.
        CaptureTarget->ClearColor = FLinearColor::Black;
        CaptureTarget->Init(CaptureResolution, PF_FloatRGBA);
        CaptureTarget->UpdateResourceImmediate(true);

        FActorSpawnParameters SpawnParameters;
        SpawnParameters.ObjectFlags |= RF_Transient;
        SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

        AActor* CaptureActor = World->SpawnActor<AActor>(AActor::StaticClass(), FTransform::Identity, SpawnParameters);
        if (!CaptureActor)
        {
            OutMessage = FText::FromString(TEXT("Editor Probe Cube Capture failed: could not spawn transient capture actor."));
            return false;
        }

        USceneCaptureComponentCube* CaptureComponent = NewObject<USceneCaptureComponentCube>(CaptureActor, TEXT("MBGIProbeCubeCapture"));
        if (!CaptureComponent)
        {
            CaptureActor->Destroy();
            FlushRenderingCommands();
            OutMessage = FText::FromString(TEXT("Editor Probe Cube Capture failed: could not allocate SceneCaptureComponentCube."));
            return false;
        }

        CaptureActor->SetRootComponent(CaptureComponent);
        CaptureComponent->TextureTarget = CaptureTarget;
        CaptureComponent->CaptureSource = SCS_SceneColorSceneDepth;
        CaptureComponent->bCaptureEveryFrame = false;
        CaptureComponent->bCaptureOnMovement = false;
        // Never persist SceneCapture ViewState for this backend.
        CaptureComponent->bAlwaysPersistRenderingState = false;
        CaptureComponent->MaxViewDistanceOverride = MaxTraceDistance;
        CaptureComponent->ShowFlags.SetPathTracing(false);
        // UE 5.4 USceneCaptureComponentCube does not expose per-component PostProcessSettings.
        // The RGBA probe capture path relies on the HDR capture source and float target. PathTracing is deliberately off.
        CaptureComponent->RegisterComponentWithWorld(World);

        UE_LOG(LogTemp, Display, TEXT("MBGI Editor Probe Cube Capture RGBA: single shared cube RT, immediate readback per probe, resolution=%d, samples=1, PathTracing=off."), CaptureResolution);

        const ECubeFace Faces[6] =
        {
            CubeFace_PosX,
            CubeFace_NegX,
            CubeFace_PosY,
            CubeFace_NegY,
            CubeFace_PosZ,
            CubeFace_NegZ
        };

        bool bSuccess = true;
        TArray<TArray<FFloat16Color>> FacePixelBuffers;
        TArray<MBGIStaticDDGIBaker::FProbeRayDataSample> RayData;
        RayData.Reserve(CaptureResolution * CaptureResolution * UE_ARRAY_COUNT(Faces));

        if (RequestedSamplesPerProbe != SamplesPerProbe)
        {
            UE_LOG(LogTemp, Warning,
                TEXT("MBGI Editor Probe Cube Capture RGBA: requested %d samples/probe, using %d sample/probe. PathTracing is hard-disabled for this D3D12 safe SceneCaptureCube backend."),
                RequestedSamplesPerProbe,
                SamplesPerProbe);
        }

        for (int32 WorkIndex = 0; WorkIndex < ProbeWorkItems.Num() && bSuccess; ++WorkIndex)
        {
            const MBGIStaticDDGIBaker::FProbeBakeWorkItem& WorkItem = ProbeWorkItems[WorkIndex];
            MBGIStaticDDGIBaker::FBakeWorkStats& WorkStats = ProbeWorkStats[WorkItem.ProbeLinear];

            RayData.Reset();
            FacePixelBuffers.Reset();

            CaptureActor->SetActorLocation(WorkItem.ProbeWorld);
            CaptureComponent->SetWorldLocation(WorkItem.ProbeWorld);

            // Do not start the next probe until this probe has finished capture, readback, and DDGI integration.
            // SamplesPerProbe is intentionally 1 while persistent accumulation is disabled.
            for (int32 SampleIndex = 0; SampleIndex < SamplesPerProbe; ++SampleIndex)
            {
                CaptureComponent->CaptureScene();
                FlushRenderingCommands();
            }

            // Read the shared target before moving the capture actor to the next probe.
            // The copied FacePixelBuffers own this probe's data after readback.
            const bool bReadSucceeded = MBGIStaticDDGIBaker::ReadProbeCaptureCubeFaces(CaptureTarget, CaptureResolution, FacePixelBuffers);

            if (!bReadSucceeded)
            {
                OutMessage = FText::FromString(FString::Printf(
                    TEXT("Editor Probe Cube Capture failed: could not read cube faces for probe %d."),
                    WorkItem.ProbeLinear));
                bSuccess = false;
                break;
            }

            for (int32 FaceIndex = 0; FaceIndex < UE_ARRAY_COUNT(Faces); ++FaceIndex)
            {
                const ECubeFace Face = Faces[FaceIndex];
                const TArray<FFloat16Color>& FacePixels = FacePixelBuffers[FaceIndex];
                const FVector FaceForward = MBGIStaticDDGIBaker::GetCubeFaceForward(Face);
                for (int32 Y = 0; Y < CaptureResolution; ++Y)
                {
                    for (int32 X = 0; X < CaptureResolution; ++X)
                    {
                        const int32 PixelIndex = Y * CaptureResolution + X;
                        const FLinearColor PixelColor(FacePixels[PixelIndex]);
                        const FVector WorldDirection = MBGIStaticDDGIBaker::GetCubeFacePixelDirection(Face, X, Y, CaptureResolution);

                        FLinearColor Radiance(PixelColor.R, PixelColor.G, PixelColor.B, 1.0f);
                        Radiance *= RadianceScale;

                        bool bFireflyClamped = false;
                        Radiance = MBGIStaticDDGIBaker::ClampFireflyRadiance(Radiance, Settings->FireflyLuminanceClamp, bFireflyClamped);
                        if (bFireflyClamped)
                        {
                            ++WorkStats.FireflyClampCount;
                        }

                        float DepthCm = PixelColor.A;
                        const bool bValidDepth = FMath::IsFinite(DepthCm) && DepthCm > SMALL_NUMBER && DepthCm < MissDepthThreshold;
                        bool bHit = bValidDepth;
                        float DistanceCm = bHit ? DepthCm : MaxTraceDistance;

                        if (bHit && Settings->bProbeCaptureCorrectViewDepthToRayDistance)
                        {
                            const float ViewDotRay = FMath::Max(0.001f, static_cast<float>(FVector::DotProduct(WorldDirection, FaceForward)));
                            DistanceCm = DepthCm / ViewDotRay;
                        }

                        if (!FMath::IsFinite(DistanceCm) || DistanceCm <= 0.0f || DistanceCm >= MaxTraceDistance)
                        {
                            bHit = false;
                            DistanceCm = MaxTraceDistance;
                        }

                        MBGIStaticDDGIBaker::FProbeRayDataSample Sample;
                        Sample.WorldDirection = WorldDirection;
                        Sample.Radiance = Radiance.GetClamped(0.0f, Settings->IrradianceClamp);
                        const float NormalizedDistance = FMath::Clamp(DistanceCm / MaxTraceDistance, 0.0f, 1.0f);
                        Sample.NormalizedDistance = NormalizedDistance;
                        Sample.NormalizedDistanceSquared = NormalizedDistance * NormalizedDistance;
                        Sample.HitRatio = bHit ? 1.0f : 0.0f;
                        RayData.Add(Sample);

                        ++WorkStats.IrradianceSampleCount;
                        ++WorkStats.DistanceRayCount;
                        if (bHit)
                        {
                            ++WorkStats.DistanceHitCount;
                        }
                    }
                }
            }

            UpdateProbeFromRayData(WorkItem, RayData, WorkStats);
        }

        CaptureComponent->TextureTarget = nullptr;
        CaptureComponent->UnregisterComponent();
        CaptureActor->Destroy();
        FlushRenderingCommands();

        return bSuccess;
    };

    // Deprecated serialized GpuSceneCapture path remains removed. EditorProbeCubeCaptureRGBA is a new editor-only ray-data source.

    bool bDxrBakeSucceeded = false;
    if (Settings->BakeBackend == EMBGIDDGIBakeBackend::EditorDxrRayTracing)
    {
        FMBGIDDGIDxrBakeInput DxrInput;
        DxrInput.ProbeCounts = Counts;
        DxrInput.VolumeLocalExtent = FVector3f(Asset->VolumeLocalExtent);
        DxrInput.LocalToWorld = FMatrix44f(ComponentTransform.ToMatrixWithScale());
        DxrInput.IrradianceAtlasSize = IrradianceAtlasSize;
        DxrInput.DistanceAtlasSize = DistanceAtlasSize;
        DxrInput.IrradianceOctSize = Asset->IrradianceOctSize;
        DxrInput.DistanceOctSize = Asset->DistanceOctSize;
        DxrInput.RaysPerProbe = FMath::Clamp(Settings->DxrRaysPerProbe, 64, 8192);
        DxrInput.BounceCount = FMath::Clamp(Settings->DxrBounceCount, 1, 4);
        DxrInput.RandomSeed = Settings->RandomSeed;
        DxrInput.MaxTraceDistanceCm = Settings->MaxTraceDistanceCm;
        DxrInput.IrradianceClamp = Settings->IrradianceClamp;
        DxrInput.SkyColor = FVector3f(Settings->SkyColor.R, Settings->SkyColor.G, Settings->SkyColor.B);
        DxrInput.GroundColor = FVector3f(Settings->GroundColor.R, Settings->GroundColor.G, Settings->GroundColor.B);
        DxrInput.EnvironmentIntensity = Settings->EnvironmentIntensity;
        DxrInput.DirectLightIntensityScale = Settings->DirectLightIntensityScale;
        DxrInput.bExcludeSkeletalMeshes = Settings->bExcludeSkeletalMeshesFromDxrBake;

        for (const MBGIStaticDDGIBaker::FStaticBakeLightSample& Light : BakeContext.Lights)
        {
            if (Light.Type == MBGIStaticDDGIBaker::EStaticBakeLightType::Directional)
            {
                const FVector Dir = Light.DirectionToLight.GetSafeNormal(SMALL_NUMBER, FVector::UpVector);
                DxrInput.DirectionalLightDirection = FVector3f(Dir);
                DxrInput.DirectionalLightColor = FVector3f(Light.Color.R, Light.Color.G, Light.Color.B) * FMath::Max(0.0f, Light.Intensity);
                break;
            }
        }

        FMBGIDDGIDxrBakeOutput DxrOutput;
        FText DxrError;
        bDxrBakeSucceeded = FMovableBakedGIDxrBake::BakeBlocking_GameThread(DxrInput, DxrOutput, DxrError, 180.0f);
        if (!bDxrBakeSucceeded)
        {
            OutMessage = DxrError.IsEmpty()
                ? FText::FromString(TEXT("Editor DXR bake failed."))
                : DxrError;
            return false;
        }

        if (DxrOutput.IrradianceData.Num() != State->IrradianceData.Num() || DxrOutput.DistanceData.Num() != State->DistanceData.Num())
        {
            OutMessage = FText::FromString(TEXT("Editor DXR bake failed: GPU readback size does not match the DDGI asset atlas layout."));
            return false;
        }

        State->IrradianceData = MoveTemp(DxrOutput.IrradianceData);
        State->DistanceData = MoveTemp(DxrOutput.DistanceData);

        for (int32 ProbeLinear = 0; ProbeLinear < ProbeCount; ++ProbeLinear)
        {
            const FIntPoint TileOrigin = MBGIStaticDDGIBaker::GetProbeTileOrigin(Asset, ProbeLinear, true);
            MBGIStaticDDGIBaker::FilterIrradianceProbeTile(
                State->IrradianceData,
                IrradianceAtlasSize,
                TileOrigin,
                Asset->IrradianceOctSize,
                Settings->IrradianceAngularFilterPasses,
                Settings->IrradianceAngularFilterStrength,
                Settings->IrradianceClamp);
        }
    }

    if (Settings->BakeBackend == EMBGIDDGIBakeBackend::CpuSceneTrace)
    {
        BakeCpuProbeRayData();
    }

    if (Settings->BakeBackend == EMBGIDDGIBakeBackend::EditorProbeCubeCaptureRGBA)
    {
        return MBGIStaticDDGIBaker::StartProbeCubeCaptureTickBakeSession(
            Component,
            Asset,
            World,
            Settings,
            StateIndex,
            PreviousState,
            Counts,
            IrradianceAtlasSize,
            DistanceAtlasSize,
            ComponentTransform,
            ProbeWorkItems,
            IrradianceWorldDirections,
            DistanceWorldDirections,
            BakeContext.Lights.Num(),
            BakeContext.IgnoredSkeletalMeshComponentCount,
            BakeStartSeconds,
            OutMessage);
    }

    if (Settings->BakeBackend != EMBGIDDGIBakeBackend::CpuSceneTrace
        && Settings->BakeBackend != EMBGIDDGIBakeBackend::EditorDxrRayTracing
        && Settings->BakeBackend != EMBGIDDGIBakeBackend::EditorProbeCubeCaptureRGBA)
    {
        OutMessage = FText::FromString(TEXT("Unsupported DDGI bake backend."));
        return false;
    }

    const MBGIStaticDDGIBaker::FBakeValidationStats ValidationStats = MBGIStaticDDGIBaker::GatherBakeValidationStats(Asset, *State, Counts);
    if (Settings->bValidateBakeOutput && !ValidationStats.IsValid())
    {
        *State = PreviousState;
        Asset->UpdateCombinedDataHash();
        OutMessage = FText::FromString(FString::Printf(
            TEXT("Static DDGI bake rejected: validation failed with %lld invalid float/value(s). The previous asset state was restored."),
            ValidationStats.InvalidFloatCount));
        UE_LOG(LogTemp, Error, TEXT("MBGI Static DDGI bake rejected: invalid=%lld, irradianceTexels=%lld, distanceTexels=%lld"),
            ValidationStats.InvalidFloatCount,
            ValidationStats.IrradianceTexelCount,
            ValidationStats.DistanceTexelCount);
        return false;
    }

    State->BakeGuid = FGuid::NewGuid();
    State->BakeTime = FDateTime::UtcNow();
    State->BakedVolumeTransform = Component->GetComponentTransform();
    State->RaysPerProbe = Settings->BakeBackend == EMBGIDDGIBakeBackend::EditorDxrRayTracing
        ? Settings->DxrRaysPerProbe
        : (Settings->BakeBackend == EMBGIDDGIBakeBackend::EditorProbeCubeCaptureRGBA
            ? FMath::Clamp(Settings->ProbeCaptureCubeResolution, 4, 16) * FMath::Clamp(Settings->ProbeCaptureCubeResolution, 4, 16) * 6 * 1
            : Settings->RaysPerProbe);
    State->BounceCount = Settings->BakeBackend == EMBGIDDGIBakeBackend::EditorDxrRayTracing ? Settings->DxrBounceCount : Settings->BounceCount;
    State->RandomSeed = Settings->RandomSeed;
    State->DataHash = MBGIStaticDDGIBaker::ComputeStateHash(*State);
    Asset->UpdateCombinedDataHash();
    Asset->MarkPackageDirty();

    Component->NotifyBakeCompleted(StateIndex);

    const bool bUsedDxrBake = Settings->BakeBackend == EMBGIDDGIBakeBackend::EditorDxrRayTracing;
    const bool bUsedProbeCubeCapture = Settings->BakeBackend == EMBGIDDGIBakeBackend::EditorProbeCubeCaptureRGBA;
    const TCHAR* BackendName = bUsedDxrBake
        ? TEXT("Editor DXR Ray Tracing")
        : (bUsedProbeCubeCapture ? TEXT("Editor Raster Probe Cube Capture RGBA") : TEXT("CPU Reference Scene Trace"));
    const TCHAR* CpuSchedulingMode = Settings->bParallelCpuBake && ProbeCount >= FMath::Max(1, Settings->ParallelProbeThreshold)
        ? TEXT("parallel per-probe")
        : TEXT("serial");

    int64 IrradianceSampleCount = 0;
    int64 FireflyClampCount = 0;
    int64 DistanceRayCount = 0;
    int64 DistanceHitCount = 0;
    for (const MBGIStaticDDGIBaker::FBakeWorkStats& WorkStat : ProbeWorkStats)
    {
        IrradianceSampleCount += WorkStat.IrradianceSampleCount;
        FireflyClampCount += WorkStat.FireflyClampCount;
        DistanceRayCount += WorkStat.DistanceRayCount;
        DistanceHitCount += WorkStat.DistanceHitCount;
    }

    const double BakeSeconds = FPlatformTime::Seconds() - BakeStartSeconds;
    if (Settings->bLogBakeStats)
    {
        UE_LOG(LogTemp, Display, TEXT("MBGI Static DDGI Bake Stats: state=%d backend=%s probes=%d cpuMode=%s seconds=%.3f lights=%d ignoredSkeletal=%d irradianceSamples=%lld fireflyClamps=%lld distanceRays=%lld distanceHits=%lld avgIrrLum=%.6f minIrrLum=%.6f maxIrrLum=%.6f avgHitRatio=%.4f invalid=%lld"),
            StateIndex,
            BackendName,
            ProbeCount,
            CpuSchedulingMode,
            BakeSeconds,
            BakeContext.Lights.Num(),
            BakeContext.IgnoredSkeletalMeshComponentCount,
            IrradianceSampleCount,
            FireflyClampCount,
            DistanceRayCount,
            DistanceHitCount,
            ValidationStats.GetAverageIrradianceLuminance(),
            ValidationStats.MinIrradianceLuminance,
            ValidationStats.MaxIrradianceLuminance,
            ValidationStats.GetAverageHitRatio(),
            ValidationStats.InvalidFloatCount);
    }

    if (Settings->bWriteBakeStatsJson)
    {
        const FString Json = MBGIStaticDDGIBaker::BuildBakeStatsJson(
            StateIndex,
            BackendName,
            Counts,
            IrradianceAtlasSize,
            DistanceAtlasSize,
            ValidationStats,
            ProbeWorkStats,
            BakeSeconds,
            BakeContext.Lights.Num(),
            BakeContext.IgnoredSkeletalMeshComponentCount);

        const FString StatsDirectory = FPaths::ProjectSavedDir() / TEXT("MovableBakedGI");
        IFileManager::Get().MakeDirectory(*StatsDirectory, true);
        const FString AssetName = Asset->GetName().Replace(TEXT("/"), TEXT("_"));
        const FString StatsFilename = StatsDirectory / FString::Printf(TEXT("%s_State_%02d_BakeStats.json"), *AssetName, StateIndex);
        FFileHelper::SaveStringToFile(Json, *StatsFilename);
    }

    OutMessage = FText::FromString(FString::Printf(
        TEXT("Baked Static DDGI state %d with %s: %d probes, CPU mode=%s, %.2fs, CPU lights=%d, sample(s)/texel=%d, bounce sample(s)/hit=%d, ignored skeletal components=%d, avg irradiance lum=%.4f, max=%.4f, hit ratio=%.2f, firefly clamps=%lld, invalid=%lld. No VolumeTexture assets generated."),
        StateIndex,
        BackendName,
        ProbeCount,
        CpuSchedulingMode,
        BakeSeconds,
        BakeContext.Lights.Num(),
        BakeContext.IrradianceSamplesPerTexel,
        BakeContext.BounceSamplesPerHit,
        BakeContext.IgnoredSkeletalMeshComponentCount,
        ValidationStats.GetAverageIrradianceLuminance(),
        ValidationStats.MaxIrradianceLuminance,
        ValidationStats.GetAverageHitRatio(),
        FireflyClampCount,
        ValidationStats.InvalidFloatCount));
    return true;
}
