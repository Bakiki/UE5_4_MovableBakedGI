#include "MovableBakedGIVolumeComponent.h"

#include "MBGIStaticDDGIAsset.h"

#include "DynamicMeshBuilder.h"
#include "Engine/Engine.h"
#include "MovableBakedGIRenderer.h"
#include "Engine/World.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Kismet/KismetRenderingLibrary.h"
#include "Materials/MaterialInterface.h"
#include "HAL/IConsoleManager.h"
#include "Math/Float16Color.h"
#include "Misc/Crc.h"
#include "PrimitiveSceneProxy.h"
#include "SceneManagement.h"
#include "TextureResource.h"

DEFINE_LOG_CATEGORY_STATIC(LogMovableBakedGIVolumeComponent, Log, All);

namespace MBGIStaticDDGIComponent
{
    static TArray<TWeakObjectPtr<UMovableBakedGIVolumeComponent>> GRegisteredVolumes;
    static uint32 GNextVolumeId = 1;

    static TAutoConsoleVariable<int32> CVarDebugProbes(
        TEXT("r.MovableBakedGI.DebugProbes"),
        0,
        TEXT("Viewport debug for MBGI probes. 0=off, 1=solid irradiance-gradient spheres, 2=solid hit-ratio spheres, 3=solid mean-distance spheres."),
        ECVF_RenderThreadSafe);

    static TAutoConsoleVariable<float> CVarDebugProbeSize(
        TEXT("r.MovableBakedGI.DebugProbeSize"),
        14.0f,
        TEXT("Viewport debug probe sphere radius in centimeters."),
        ECVF_RenderThreadSafe);

    static TAutoConsoleVariable<int32> CVarDebugProbeSegments(
        TEXT("r.MovableBakedGI.DebugProbeSegments"),
        8,
        TEXT("Viewport debug probe solid sphere segment count. Keep this low for large probe volumes."),
        ECVF_RenderThreadSafe);

    static TAutoConsoleVariable<int32> CVarDebugProbeMaxCount(
        TEXT("r.MovableBakedGI.DebugProbeMaxCount"),
        512,
        TEXT("Maximum number of probe spheres drawn in the viewport. 0 means unlimited and can be slow for large volumes."),
        ECVF_RenderThreadSafe);

    static TAutoConsoleVariable<int32> CVarDebugProbeStride(
        TEXT("r.MovableBakedGI.DebugProbeStride"),
        1,
        TEXT("Draw every Nth debug probe sphere. 1 draws every selected probe."),
        ECVF_RenderThreadSafe);

    static TAutoConsoleVariable<float> CVarDebugProbeMaxDrawDistance(
        TEXT("r.MovableBakedGI.DebugProbeMaxDrawDistance"),
        5000.0f,
        TEXT("Maximum distance in cm from the view origin for drawing debug probe spheres. 0 disables distance culling."),
        ECVF_RenderThreadSafe);

    static TAutoConsoleVariable<float> CVarDebugProbeExposure(
        TEXT("r.MovableBakedGI.DebugProbeExposure"),
        0.08f,
        TEXT("Display exposure multiplier for irradiance debug probe colors. Lower values prevent HDR irradiance from clipping to white."),
        ECVF_RenderThreadSafe);

    static TAutoConsoleVariable<int32> CVarDebugProbeToneMap(
        TEXT("r.MovableBakedGI.DebugProbeToneMap"),
        1,
        TEXT("Apply Reinhard tonemapping to irradiance debug probe colors before converting to vertex color."),
        ECVF_RenderThreadSafe);

    static FLinearColor ReadRGBA16FTexelSafe(const TArray<uint8>& AtlasData, int32 TexelIndex)
    {
        const int32 ByteOffset = TexelIndex * MBGI_RGBA16F_BYTES_PER_TEXEL;
        if (ByteOffset < 0 || ByteOffset + MBGI_RGBA16F_BYTES_PER_TEXEL > AtlasData.Num())
        {
            return FLinearColor::Black;
        }

        FFloat16Color HalfColor;
        FMemory::Memcpy(&HalfColor, AtlasData.GetData() + ByteOffset, MBGI_RGBA16F_BYTES_PER_TEXEL);
        return FLinearColor(HalfColor);
    }

    static FLinearColor SanitizeDebugIrradianceColor(FLinearColor Color)
    {
        if (!FMath::IsFinite(Color.R) || !FMath::IsFinite(Color.G) || !FMath::IsFinite(Color.B))
        {
            return FLinearColor::Black;
        }

        Color.R = FMath::Max(0.0f, Color.R);
        Color.G = FMath::Max(0.0f, Color.G);
        Color.B = FMath::Max(0.0f, Color.B);
        Color.A = 1.0f;
        return Color;
    }

    static FLinearColor ApplyDebugProbeIrradianceDisplayTransform(FLinearColor Color)
    {
        Color = SanitizeDebugIrradianceColor(Color);
        Color *= FMath::Max(0.0f, CVarDebugProbeExposure.GetValueOnRenderThread());

        if (CVarDebugProbeToneMap.GetValueOnRenderThread() != 0)
        {
            Color.R = Color.R / (1.0f + Color.R);
            Color.G = Color.G / (1.0f + Color.G);
            Color.B = Color.B / (1.0f + Color.B);
        }

        Color.R = FMath::Clamp(Color.R, 0.0f, 1.0f);
        Color.G = FMath::Clamp(Color.G, 0.0f, 1.0f);
        Color.B = FMath::Clamp(Color.B, 0.0f, 1.0f);
        Color.A = 1.0f;
        return Color;
    }

    static FVector2D OctaEncodeDebug(const FVector& Direction)
    {
        const FVector N = Direction.GetSafeNormal(SMALL_NUMBER, FVector::UpVector);
        const float L1 = static_cast<float>(FMath::Abs(N.X) + FMath::Abs(N.Y) + FMath::Abs(N.Z));
        const float InvL1 = 1.0f / FMath::Max(SMALL_NUMBER, L1);
        FVector2D Encoded(static_cast<float>(N.X) * InvL1, static_cast<float>(N.Y) * InvL1);

        if (N.Z < 0.0)
        {
            const float X = (1.0f - FMath::Abs(Encoded.Y)) * (Encoded.X >= 0.0f ? 1.0f : -1.0f);
            const float Y = (1.0f - FMath::Abs(Encoded.X)) * (Encoded.Y >= 0.0f ? 1.0f : -1.0f);
            Encoded = FVector2D(X, Y);
        }

        return Encoded * 0.5f + FVector2D(0.5f, 0.5f);
    }

    static FLinearColor GetProbeIrradianceColorForLocalDirection(const UMBGIStaticDDGIAsset* Asset, const FMBGIDDGIState* State, int32 ProbeLinear, const FVector& LocalDirection)
    {
        if (!Asset || !State || !State->HasData() || ProbeLinear < 0 || Asset->IrradianceOctSize <= 0)
        {
            return FLinearColor(1.0f, 0.0f, 1.0f, 1.0f);
        }

        const FIntPoint AtlasSize = Asset->GetIrradianceAtlasSize();
        const int32 TileOuterSize = Asset->GetIrradianceTileOuterSize();
        const int32 TilesPerRow = FMath::Max(1, AtlasSize.X / FMath::Max(1, TileOuterSize));
        const FIntPoint Origin((ProbeLinear % TilesPerRow) * TileOuterSize, (ProbeLinear / TilesPerRow) * TileOuterSize);

        const FVector2D UV = OctaEncodeDebug(LocalDirection);
        const int32 X = FMath::Clamp(FMath::RoundToInt(UV.X * static_cast<float>(Asset->IrradianceOctSize - 1)), 0, Asset->IrradianceOctSize - 1);
        const int32 Y = FMath::Clamp(FMath::RoundToInt(UV.Y * static_cast<float>(Asset->IrradianceOctSize - 1)), 0, Asset->IrradianceOctSize - 1);
        const int32 PixelX = Origin.X + 1 + X;
        const int32 PixelY = Origin.Y + 1 + Y;
        if (PixelX < 0 || PixelY < 0 || PixelX >= AtlasSize.X || PixelY >= AtlasSize.Y)
        {
            return FLinearColor(1.0f, 0.0f, 1.0f, 1.0f);
        }

        return SanitizeDebugIrradianceColor(ReadRGBA16FTexelSafe(State->IrradianceData, PixelY * AtlasSize.X + PixelX));
    }

    static FLinearColor GetProbeAverageIrradianceColor(const UMBGIStaticDDGIAsset* Asset, const FMBGIDDGIState* State, int32 ProbeLinear)
    {
        if (!Asset || !State || !State->HasData() || ProbeLinear < 0)
        {
            return FLinearColor(1.0f, 0.0f, 1.0f, 1.0f);
        }

        const FIntPoint AtlasSize = Asset->GetIrradianceAtlasSize();
        const int32 TileOuterSize = Asset->GetIrradianceTileOuterSize();
        const int32 TilesPerRow = FMath::Max(1, AtlasSize.X / FMath::Max(1, TileOuterSize));
        const FIntPoint Origin((ProbeLinear % TilesPerRow) * TileOuterSize, (ProbeLinear / TilesPerRow) * TileOuterSize);

        FLinearColor Sum = FLinearColor::Black;
        int32 Count = 0;
        for (int32 Y = 0; Y < Asset->IrradianceOctSize; ++Y)
        {
            for (int32 X = 0; X < Asset->IrradianceOctSize; ++X)
            {
                const int32 PixelX = Origin.X + 1 + X;
                const int32 PixelY = Origin.Y + 1 + Y;
                if (PixelX < 0 || PixelY < 0 || PixelX >= AtlasSize.X || PixelY >= AtlasSize.Y)
                {
                    continue;
                }
                Sum += ReadRGBA16FTexelSafe(State->IrradianceData, PixelY * AtlasSize.X + PixelX);
                ++Count;
            }
        }

        return Count > 0 ? SanitizeDebugIrradianceColor(Sum / static_cast<float>(Count)) : FLinearColor(1.0f, 0.0f, 1.0f, 1.0f);
    }

    static FLinearColor GetProbeAverageDistanceDebugColor(const UMBGIStaticDDGIAsset* Asset, const FMBGIDDGIState* State, int32 ProbeLinear, int32 Mode)
    {
        if (!Asset || !State || !State->HasData() || ProbeLinear < 0)
        {
            return FLinearColor(1.0f, 0.0f, 1.0f, 1.0f);
        }

        const FIntPoint AtlasSize = Asset->GetDistanceAtlasSize();
        const int32 TileOuterSize = Asset->GetDistanceTileOuterSize();
        const int32 TilesPerRow = FMath::Max(1, AtlasSize.X / FMath::Max(1, TileOuterSize));
        const FIntPoint Origin((ProbeLinear % TilesPerRow) * TileOuterSize, (ProbeLinear / TilesPerRow) * TileOuterSize);

        float MeanDistanceSum = 0.0f;
        float HitRatioSum = 0.0f;
        int32 Count = 0;
        for (int32 Y = 0; Y < Asset->DistanceOctSize; ++Y)
        {
            for (int32 X = 0; X < Asset->DistanceOctSize; ++X)
            {
                const int32 PixelX = Origin.X + 1 + X;
                const int32 PixelY = Origin.Y + 1 + Y;
                if (PixelX < 0 || PixelY < 0 || PixelX >= AtlasSize.X || PixelY >= AtlasSize.Y)
                {
                    continue;
                }
                const FLinearColor Value = ReadRGBA16FTexelSafe(State->DistanceData, PixelY * AtlasSize.X + PixelX);
                MeanDistanceSum += FMath::Clamp(Value.R, 0.0f, 1.0f);
                HitRatioSum += FMath::Clamp(Value.B, 0.0f, 1.0f);
                ++Count;
            }
        }

        const float MeanDistance = Count > 0 ? MeanDistanceSum / static_cast<float>(Count) : 1.0f;
        const float HitRatio = Count > 0 ? HitRatioSum / static_cast<float>(Count) : 0.0f;
        if (Mode == 2)
        {
            return FLinearColor(1.0f - HitRatio, HitRatio, 0.1f, 1.0f);
        }
        return FLinearColor(1.0f - MeanDistance, 0.2f, MeanDistance, 1.0f);
    }

    struct FDebugProbeMarker
    {
        FVector WorldPosition = FVector::ZeroVector;
        FLinearColor IrradianceColor = FLinearColor::White;
        FLinearColor HitRatioColor = FLinearColor::White;
        FLinearColor MeanDistanceColor = FLinearColor::White;
        FLinearColor IrradianceGradientAxisColors[6]
        {
            FLinearColor::White,
            FLinearColor::White,
            FLinearColor::White,
            FLinearColor::White,
            FLinearColor::White,
            FLinearColor::White
        };
    };

    class FMBGIProbeDebugSceneProxy final : public FPrimitiveSceneProxy
    {
    public:
        FMBGIProbeDebugSceneProxy(const UMovableBakedGIVolumeComponent* InComponent, TArray<FDebugProbeMarker>&& InMarkers)
            : FPrimitiveSceneProxy(InComponent)
            , Markers(MoveTemp(InMarkers))
            , Bounds(InComponent->Bounds)
            , ComponentToWorldTransform(InComponent->GetComponentTransform())
        {
        }

        virtual SIZE_T GetTypeHash() const override
        {
            static size_t UniquePointer;
            return reinterpret_cast<size_t>(&UniquePointer);
        }

        virtual void GetDynamicMeshElements(const TArray<const FSceneView*>& Views, const FSceneViewFamily& ViewFamily, uint32 VisibilityMap, FMeshElementCollector& Collector) const override
        {
            const int32 DebugMode = CVarDebugProbes.GetValueOnRenderThread();
            if (DebugMode <= 0 || Markers.Num() == 0)
            {
                return;
            }

            const float Radius = FMath::Max(1.0f, CVarDebugProbeSize.GetValueOnRenderThread());
            const int32 Segments = FMath::Clamp(CVarDebugProbeSegments.GetValueOnRenderThread(), 4, 24);
            const int32 MaxCountCVar = CVarDebugProbeMaxCount.GetValueOnRenderThread();
            const int32 DrawLimit = MaxCountCVar <= 0 ? Markers.Num() : FMath::Min(Markers.Num(), MaxCountCVar);
            const int32 ProbeStride = FMath::Max(1, CVarDebugProbeStride.GetValueOnRenderThread());
            const float DebugProbeMaxDrawDistanceCm = FMath::Max(0.0f, CVarDebugProbeMaxDrawDistance.GetValueOnRenderThread());
            const float DebugProbeMaxDrawDistanceSq = DebugProbeMaxDrawDistanceCm > 0.0f ? FMath::Square(DebugProbeMaxDrawDistanceCm) : 0.0f;

            const FMaterialRenderProxy* MaterialProxy = GetSolidSphereMaterialProxy();

            for (int32 ViewIndex = 0; ViewIndex < Views.Num(); ++ViewIndex)
            {
                if ((VisibilityMap & (1 << ViewIndex)) == 0)
                {
                    continue;
                }

                const FSceneView* View = Views[ViewIndex];
                const FVector ViewOrigin = View ? View->ViewMatrices.GetViewOrigin() : FVector::ZeroVector;

                // Batch every probe sphere into ONE builder so all probes cost a single draw call instead of one
                // per sphere (the previous per-sphere GetMesh was the cause of the "show all" slowdown, x2 in VR).
                // The per-marker PDI wire path is only a fallback for the rare case the engine vertex-colour
                // material is unavailable.
                FDynamicMeshBuilder MeshBuilder(View->GetFeatureLevel());
                FPrimitiveDrawInterface* FallbackPDI = MaterialProxy ? nullptr : Collector.GetPDI(ViewIndex);
                bool bAnyBatched = false;

                int32 DrawnCount = 0;
                for (int32 MarkerIndex = 0; MarkerIndex < Markers.Num(); MarkerIndex += ProbeStride)
                {
                    if (DrawLimit > 0 && DrawnCount >= DrawLimit)
                    {
                        break;
                    }

                    const FDebugProbeMarker& Marker = Markers[MarkerIndex];
                    if (DebugProbeMaxDrawDistanceSq > 0.0f && FVector::DistSquared(ViewOrigin, Marker.WorldPosition) > DebugProbeMaxDrawDistanceSq)
                    {
                        continue;
                    }
                    ++DrawnCount;

                    if (!MaterialProxy)
                    {
                        if (DebugMode == 1)
                        {
                            DrawIrradianceGradientSphere(FallbackPDI, Marker, Radius, Segments);
                        }
                        else
                        {
                            const FLinearColor C = DebugMode == 2 ? Marker.HitRatioColor : Marker.MeanDistanceColor;
                            DrawUniformWireSphere(FallbackPDI, Marker.WorldPosition, Radius, Segments, C);
                        }
                        continue;
                    }

                    if (DebugMode == 1)
                    {
                        BuildSolidSphereMesh(MeshBuilder, Marker.WorldPosition, Radius, Segments,
                            EDebugSphereColorMode::IrradianceGradient, &Marker, FLinearColor::Black);
                    }
                    else
                    {
                        const FLinearColor C = DebugMode == 2 ? Marker.HitRatioColor : Marker.MeanDistanceColor;
                        BuildSolidSphereMesh(MeshBuilder, Marker.WorldPosition, Radius, Segments,
                            EDebugSphereColorMode::Uniform, nullptr, C);
                    }
                    bAnyBatched = true;
                }

                if (bAnyBatched)
                {
                    MeshBuilder.GetMesh(FMatrix::Identity, MaterialProxy, SDPG_Foreground, false, false, ViewIndex, Collector);
                }
            }
        }

        static FLinearColor SampleIrradianceGradient(const FDebugProbeMarker& Marker, const FVector& LocalDirection)
        {
            const FVector D = LocalDirection.GetSafeNormal(SMALL_NUMBER, FVector::UpVector);
            const float XP = FMath::Square(FMath::Max(0.0f, static_cast<float>(D.X)));
            const float XN = FMath::Square(FMath::Max(0.0f, static_cast<float>(-D.X)));
            const float YP = FMath::Square(FMath::Max(0.0f, static_cast<float>(D.Y)));
            const float YN = FMath::Square(FMath::Max(0.0f, static_cast<float>(-D.Y)));
            const float ZP = FMath::Square(FMath::Max(0.0f, static_cast<float>(D.Z)));
            const float ZN = FMath::Square(FMath::Max(0.0f, static_cast<float>(-D.Z)));
            const float WeightSum = XP + XN + YP + YN + ZP + ZN;
            if (WeightSum <= SMALL_NUMBER)
            {
                return Marker.IrradianceColor;
            }

            FLinearColor Color =
                Marker.IrradianceGradientAxisColors[0] * XP +
                Marker.IrradianceGradientAxisColors[1] * XN +
                Marker.IrradianceGradientAxisColors[2] * YP +
                Marker.IrradianceGradientAxisColors[3] * YN +
                Marker.IrradianceGradientAxisColors[4] * ZP +
                Marker.IrradianceGradientAxisColors[5] * ZN;
            Color /= WeightSum;
            Color.A = 1.0f;
            return Color;
        }

        FVector LocalSphereOffset(const FVector& LocalDirection, float Radius) const
        {
            return ComponentToWorldTransform.TransformVectorNoScale(LocalDirection).GetSafeNormal(SMALL_NUMBER, FVector::UpVector) * Radius;
        }

        const FMaterialRenderProxy* GetSolidSphereMaterialProxy() const
        {
            // UE 5.4 plugin-safe path: rely on the engine vertex-color material for solid debug meshes.
            // Do not use UMaterial::GetDefaultMaterial(MD_Surface) here: MD_Surface is an unscoped
            // EMaterialDomain value and has caused Rocket/plugin compile issues in this context.
            return (GEngine && GEngine->VertexColorMaterial) ? GEngine->VertexColorMaterial->GetRenderProxy() : nullptr;
        }

        int32 AddSolidSphereVertex(
            FDynamicMeshBuilder& MeshBuilder,
            const FVector& Center,
            const FVector& LocalDirection,
            float Radius,
            const FLinearColor& LinearColor,
            float U,
            float V) const
        {
            const FVector SafeLocalDirection = LocalDirection.GetSafeNormal(SMALL_NUMBER, FVector::UpVector);
            const FVector WorldNormal = ComponentToWorldTransform.TransformVectorNoScale(SafeLocalDirection).GetSafeNormal(SMALL_NUMBER, FVector::UpVector);
            const FVector WorldPosition = Center + WorldNormal * Radius;

            FVector TangentX = FVector::CrossProduct(FVector::UpVector, WorldNormal).GetSafeNormal(SMALL_NUMBER, FVector::RightVector);
            if (TangentX.IsNearlyZero())
            {
                TangentX = FVector::CrossProduct(FVector::RightVector, WorldNormal).GetSafeNormal(SMALL_NUMBER, FVector::ForwardVector);
            }
            const FVector TangentY = FVector::CrossProduct(WorldNormal, TangentX).GetSafeNormal(SMALL_NUMBER, FVector::UpVector);

            FDynamicMeshVertex Vertex;
            Vertex.Position = FVector3f(WorldPosition);
            Vertex.TextureCoordinate[0] = FVector2f(U, V);
            Vertex.Color = LinearColor.ToFColor(false);
            Vertex.SetTangents(FVector3f(TangentX), FVector3f(TangentY), FVector3f(WorldNormal));
            return MeshBuilder.AddVertex(Vertex);
        }

        enum class EDebugSphereColorMode : uint8
        {
            IrradianceGradient,
            Uniform
        };

        void BuildSolidSphereMesh(
            FDynamicMeshBuilder& MeshBuilder,
            const FVector& Center,
            float Radius,
            int32 Segments,
            EDebugSphereColorMode ColorMode,
            const FDebugProbeMarker* Marker,
            const FLinearColor& UniformColor) const
        {
            const int32 LongitudeSteps = FMath::Clamp(Segments, 8, 64);
            const int32 LatitudeSteps = FMath::Clamp(Segments / 2, 4, 32);

            // Capture the first vertex index so this sphere's triangles are offset correctly even when many
            // spheres are appended into a single shared builder (one draw call for all probes).
            int32 BaseIndex = INDEX_NONE;
            for (int32 Lat = 0; Lat <= LatitudeSteps; ++Lat)
            {
                const float V = static_cast<float>(Lat) / static_cast<float>(LatitudeSteps);
                const float Phi = -0.5f * UE_PI + V * UE_PI;
                const float CosPhi = FMath::Cos(Phi);
                const float SinPhi = FMath::Sin(Phi);

                for (int32 Lon = 0; Lon <= LongitudeSteps; ++Lon)
                {
                    const float U = static_cast<float>(Lon) / static_cast<float>(LongitudeSteps);
                    const float Theta = U * 2.0f * UE_PI;
                    const float CosTheta = FMath::Cos(Theta);
                    const float SinTheta = FMath::Sin(Theta);
                    const FVector LocalDirection(CosPhi * CosTheta, CosPhi * SinTheta, SinPhi);
                    FLinearColor VertexColor = UniformColor;
                    if (ColorMode == EDebugSphereColorMode::IrradianceGradient && Marker)
                    {
                        VertexColor = ApplyDebugProbeIrradianceDisplayTransform(SampleIrradianceGradient(*Marker, LocalDirection));
                    }
                    const int32 VertexIndex = AddSolidSphereVertex(MeshBuilder, Center, LocalDirection, Radius, VertexColor, U, V);
                    if (BaseIndex == INDEX_NONE)
                    {
                        BaseIndex = VertexIndex;
                    }
                }
            }

            const int32 RowStride = LongitudeSteps + 1;
            for (int32 Lat = 0; Lat < LatitudeSteps; ++Lat)
            {
                for (int32 Lon = 0; Lon < LongitudeSteps; ++Lon)
                {
                    const int32 I0 = BaseIndex + Lat * RowStride + Lon;
                    const int32 I1 = I0 + 1;
                    const int32 I2 = I0 + RowStride;
                    const int32 I3 = I2 + 1;

                    MeshBuilder.AddTriangle(I0, I2, I1);
                    MeshBuilder.AddTriangle(I1, I2, I3);
                }
            }
        }

        void DrawIrradianceGradientRing(FPrimitiveDrawInterface* PDI, const FDebugProbeMarker& Marker, float Radius, int32 Segments, int32 Plane) const
        {
            FVector PrevLocal = FVector::ForwardVector;
            for (int32 SegmentIndex = 0; SegmentIndex <= Segments; ++SegmentIndex)
            {
                const float Angle = 2.0f * UE_PI * static_cast<float>(SegmentIndex) / static_cast<float>(Segments);
                const float S = FMath::Sin(Angle);
                const float C = FMath::Cos(Angle);

                FVector LocalDirection = FVector::ForwardVector;
                if (Plane == 0)
                {
                    LocalDirection = FVector(C, S, 0.0f);
                }
                else if (Plane == 1)
                {
                    LocalDirection = FVector(C, 0.0f, S);
                }
                else
                {
                    LocalDirection = FVector(0.0f, C, S);
                }

                if (SegmentIndex > 0)
                {
                    const FVector MidLocalDirection = (PrevLocal + LocalDirection).GetSafeNormal(SMALL_NUMBER, LocalDirection);
                    const FLinearColor SegmentColor = ApplyDebugProbeIrradianceDisplayTransform(SampleIrradianceGradient(Marker, MidLocalDirection));
                    PDI->DrawLine(
                        Marker.WorldPosition + LocalSphereOffset(PrevLocal, Radius),
                        Marker.WorldPosition + LocalSphereOffset(LocalDirection, Radius),
                        SegmentColor,
                        SDPG_Foreground,
                        1.75f);
                }

                PrevLocal = LocalDirection;
            }
        }

        void DrawUniformWireRing(FPrimitiveDrawInterface* PDI, const FVector& Center, float Radius, int32 Segments, int32 Plane, const FLinearColor& Color) const
        {
            FVector PrevLocal = FVector::ForwardVector;
            for (int32 SegmentIndex = 0; SegmentIndex <= Segments; ++SegmentIndex)
            {
                const float Angle = 2.0f * UE_PI * static_cast<float>(SegmentIndex) / static_cast<float>(Segments);
                const float S = FMath::Sin(Angle);
                const float C = FMath::Cos(Angle);

                FVector LocalDirection = FVector::ForwardVector;
                if (Plane == 0)
                {
                    LocalDirection = FVector(C, S, 0.0f);
                }
                else if (Plane == 1)
                {
                    LocalDirection = FVector(C, 0.0f, S);
                }
                else
                {
                    LocalDirection = FVector(0.0f, C, S);
                }

                if (SegmentIndex > 0)
                {
                    PDI->DrawLine(
                        Center + LocalSphereOffset(PrevLocal, Radius),
                        Center + LocalSphereOffset(LocalDirection, Radius),
                        Color,
                        SDPG_Foreground,
                        1.75f);
                }

                PrevLocal = LocalDirection;
            }
        }

        void DrawIrradianceGradientSphere(FPrimitiveDrawInterface* PDI, const FDebugProbeMarker& Marker, float Radius, int32 Segments) const
        {
            DrawIrradianceGradientRing(PDI, Marker, Radius, Segments, 0);
            DrawIrradianceGradientRing(PDI, Marker, Radius, Segments, 1);
            DrawIrradianceGradientRing(PDI, Marker, Radius, Segments, 2);
            PDI->DrawPoint(Marker.WorldPosition, ApplyDebugProbeIrradianceDisplayTransform(Marker.IrradianceColor), Radius * 0.75f, SDPG_Foreground);
        }

        void DrawUniformWireSphere(FPrimitiveDrawInterface* PDI, const FVector& Center, float Radius, int32 Segments, const FLinearColor& Color) const
        {
            DrawUniformWireRing(PDI, Center, Radius, Segments, 0, Color);
            DrawUniformWireRing(PDI, Center, Radius, Segments, 1, Color);
            DrawUniformWireRing(PDI, Center, Radius, Segments, 2, Color);
            PDI->DrawPoint(Center, Color, Radius * 0.75f, SDPG_Foreground);
        }

        virtual FPrimitiveViewRelevance GetViewRelevance(const FSceneView* View) const override
        {
            FPrimitiveViewRelevance Result;
            const int32 DebugMode = CVarDebugProbes.GetValueOnAnyThread();
            Result.bDrawRelevance = DebugMode > 0 && IsShown(View);
            Result.bDynamicRelevance = true;
            Result.bEditorPrimitiveRelevance = UseEditorCompositing(View);
            return Result;
        }

        virtual uint32 GetMemoryFootprint() const override
        {
            return sizeof(*this) + GetAllocatedSize();
        }

        uint32 GetAllocatedSize() const
        {
            return Markers.GetAllocatedSize();
        }

    private:
        TArray<FDebugProbeMarker> Markers;
        FBoxSphereBounds Bounds;
        FTransform ComponentToWorldTransform;
    };

    static FVector4f MakeMatrixColumnForShader(const FMatrix& WorldToVolumeNDC, int32 ColumnIndex)
    {
        return FVector4f(
            static_cast<float>(WorldToVolumeNDC.M[0][ColumnIndex]),
            static_cast<float>(WorldToVolumeNDC.M[1][ColumnIndex]),
            static_cast<float>(WorldToVolumeNDC.M[2][ColumnIndex]),
            static_cast<float>(WorldToVolumeNDC.M[3][ColumnIndex]));
    }
}

UMovableBakedGIVolumeComponent::UMovableBakedGIVolumeComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
    bTickInEditor = false;
    SetCollisionEnabled(ECollisionEnabled::NoCollision);
    SetGenerateOverlapEvents(false);
    bUseAsOccluder = false;

    // The whole point of this plugin is a relocatable probe volume: moving the actor re-pushes
    // WorldToVolume to the render thread (see OnUpdateTransform), so the baked field follows it.
    // Static mobility would block runtime moves (BP SetWorldLocation / attach-to-player), so the
    // volume is Movable by default. Existing placed instances that never stored a Mobility delta
    // inherit this new default via delta serialization.
    Mobility = EComponentMobility::Movable;
}

void UMovableBakedGIVolumeComponent::PostLoad()
{
    Super::PostLoad();
    PrimaryComponentTick.bCanEverTick = false;
}

void UMovableBakedGIVolumeComponent::OnRegister()
{
    Super::OnRegister();

    if (VolumeId == 0)
    {
        VolumeId = MBGIStaticDDGIComponent::GNextVolumeId++;
        if (MBGIStaticDDGIComponent::GNextVolumeId == 0)
        {
            MBGIStaticDDGIComponent::GNextVolumeId = 1;
        }
    }

    MBGIStaticDDGIComponent::GRegisteredVolumes.RemoveAll([](const TWeakObjectPtr<UMovableBakedGIVolumeComponent>& Existing)
    {
        return !Existing.IsValid();
    });
    MBGIStaticDDGIComponent::GRegisteredVolumes.AddUnique(this);

    QueueRenderStateUpdate(true);
}

void UMovableBakedGIVolumeComponent::UpdateRuntimeSkyRenderTarget()
{
    UWorld* World = GetWorld();
    if (!bUseSkyMaterial || !SkyMaterial || !World)
    {
        SkyRuntimeRT = nullptr; // outside-volume fill falls back to the flat Sky Colour
        LastRenderedSkyMaterial = nullptr;
        return;
    }

    // The equirect sky is independent of the volume transform, so only (re)render when the material changed.
    // This keeps box-handle drags / property tweaks cheap (they push the render state many times per second).
    if (SkyRuntimeRT && LastRenderedSkyMaterial == SkyMaterial)
    {
        return;
    }

    if (!SkyRuntimeRT)
    {
        // Small equirect: sampled by surface normal it gives a soft, diffuse-like sky fill for objects outside
        // any volume, matching the same material sky the bake used inside the volume.
        SkyRuntimeRT = NewObject<UTextureRenderTarget2D>(this);
        SkyRuntimeRT->RenderTargetFormat = RTF_RGBA16f; // HDR
        SkyRuntimeRT->bForceLinearGamma = true;
        SkyRuntimeRT->ClearColor = FLinearColor::Black;
        SkyRuntimeRT->InitAutoFormat(64, 32);
        SkyRuntimeRT->UpdateResourceImmediate(true);
    }

    UKismetRenderingLibrary::DrawMaterialToRenderTarget(World, SkyRuntimeRT, SkyMaterial);
    LastRenderedSkyMaterial = SkyMaterial;
}

void UMovableBakedGIVolumeComponent::OnUnregister()
{
    QueueRenderStateRemove();
    MBGIStaticDDGIComponent::GRegisteredVolumes.Remove(this);
    Super::OnUnregister();
}

void UMovableBakedGIVolumeComponent::OnUpdateTransform(EUpdateTransformFlags UpdateTransformFlags, ETeleportType Teleport)
{
    Super::OnUpdateTransform(UpdateTransformFlags, Teleport);
    QueueRenderStateUpdate(false);
}

#if WITH_EDITOR
void UMovableBakedGIVolumeComponent::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
    Super::PostEditChangeProperty(PropertyChangedEvent);

    const FName PropertyName = PropertyChangedEvent.Property ? PropertyChangedEvent.Property->GetFName() : NAME_None;
    const bool bResourceProperty =
        PropertyName == GET_MEMBER_NAME_CHECKED(UMovableBakedGIVolumeComponent, DDGIAsset) ||
        PropertyName == GET_MEMBER_NAME_CHECKED(UMovableBakedGIVolumeComponent, StateAIndex) ||
        PropertyName == GET_MEMBER_NAME_CHECKED(UMovableBakedGIVolumeComponent, StateBIndex);

    QueueRenderStateUpdate(bResourceProperty);
    RefreshViewportDebugProxy();
}
#endif


void UMovableBakedGIVolumeComponent::GetUsedMaterials(TArray<UMaterialInterface*>& OutMaterials, bool bGetDebugMaterials) const
{
    Super::GetUsedMaterials(OutMaterials, bGetDebugMaterials);

    // UE 5.4 validates that every material render proxy used by a PrimitiveSceneProxy
    // is also reported by the owning primitive component. The solid probe debug spheres
    // use GEngine->VertexColorMaterial for vertex-colored FDynamicMeshBuilder output,
    // so the component must report that material here before the proxy renders.
    if (GEngine && GEngine->VertexColorMaterial)
    {
        OutMaterials.AddUnique(GEngine->VertexColorMaterial);
    }
}

FPrimitiveSceneProxy* UMovableBakedGIVolumeComponent::CreateSceneProxy()
{
    if (!DDGIAsset || !DDGIAsset->IsStateIndexValid(StateAIndex))
    {
        return nullptr;
    }

    const FMBGIDDGIState* StateA = DDGIAsset->GetState(StateAIndex);
    const FMBGIDDGIState* StateB = DDGIAsset->GetState(StateBIndex);
    const bool bHasValidB = StateB && StateB->HasData() && StateBIndex != StateAIndex;
    const float EffectiveBlendAlpha = bHasValidB ? FMath::Clamp(BlendAlpha, 0.0f, 1.0f) : 0.0f;

    const FIntVector Counts(
        FMath::Max(1, DDGIAsset->ProbeCounts.X),
        FMath::Max(1, DDGIAsset->ProbeCounts.Y),
        FMath::Max(1, DDGIAsset->ProbeCounts.Z));
    const int32 ProbeCount = Counts.X * Counts.Y * Counts.Z;
    if (ProbeCount <= 0 || !StateA || !StateA->HasData())
    {
        return nullptr;
    }

    TArray<MBGIStaticDDGIComponent::FDebugProbeMarker> Markers;
    Markers.Reserve(ProbeCount);

    const FVector Extent = DDGIAsset->VolumeLocalExtent.ComponentMax(FVector(1.0, 1.0, 1.0));
    const FTransform ComponentTransform = GetComponentTransform();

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

                FLinearColor IrradianceColor = MBGIStaticDDGIComponent::GetProbeAverageIrradianceColor(DDGIAsset, StateA, ProbeLinear);
                FLinearColor HitRatioColor = MBGIStaticDDGIComponent::GetProbeAverageDistanceDebugColor(DDGIAsset, StateA, ProbeLinear, 2);
                FLinearColor MeanDistanceColor = MBGIStaticDDGIComponent::GetProbeAverageDistanceDebugColor(DDGIAsset, StateA, ProbeLinear, 3);

                if (bHasValidB)
                {
                    IrradianceColor = FLinearColor::LerpUsingHSV(
                        IrradianceColor,
                        MBGIStaticDDGIComponent::GetProbeAverageIrradianceColor(DDGIAsset, StateB, ProbeLinear),
                        EffectiveBlendAlpha);
                    HitRatioColor = FLinearColor::LerpUsingHSV(
                        HitRatioColor,
                        MBGIStaticDDGIComponent::GetProbeAverageDistanceDebugColor(DDGIAsset, StateB, ProbeLinear, 2),
                        EffectiveBlendAlpha);
                    MeanDistanceColor = FLinearColor::LerpUsingHSV(
                        MeanDistanceColor,
                        MBGIStaticDDGIComponent::GetProbeAverageDistanceDebugColor(DDGIAsset, StateB, ProbeLinear, 3),
                        EffectiveBlendAlpha);
                }

                MBGIStaticDDGIComponent::FDebugProbeMarker Marker;
                Marker.WorldPosition = ComponentTransform.TransformPosition(LocalProbe);
                Marker.IrradianceColor = IrradianceColor;
                Marker.HitRatioColor = HitRatioColor;
                Marker.MeanDistanceColor = MeanDistanceColor;

                const FVector GradientDirections[6] =
                {
                    FVector::ForwardVector,
                    -FVector::ForwardVector,
                    FVector::RightVector,
                    -FVector::RightVector,
                    FVector::UpVector,
                    -FVector::UpVector
                };

                for (int32 AxisIndex = 0; AxisIndex < UE_ARRAY_COUNT(GradientDirections); ++AxisIndex)
                {
                    FLinearColor AxisColor = MBGIStaticDDGIComponent::GetProbeIrradianceColorForLocalDirection(DDGIAsset, StateA, ProbeLinear, GradientDirections[AxisIndex]);
                    if (bHasValidB)
                    {
                        AxisColor = FLinearColor::LerpUsingHSV(
                            AxisColor,
                            MBGIStaticDDGIComponent::GetProbeIrradianceColorForLocalDirection(DDGIAsset, StateB, ProbeLinear, GradientDirections[AxisIndex]),
                            EffectiveBlendAlpha);
                    }
                    Marker.IrradianceGradientAxisColors[AxisIndex] = AxisColor;
                }

                Markers.Add(Marker);
            }
        }
    }

    return new MBGIStaticDDGIComponent::FMBGIProbeDebugSceneProxy(this, MoveTemp(Markers));
}

FBoxSphereBounds UMovableBakedGIVolumeComponent::CalcBounds(const FTransform& LocalToWorld) const
{
    const FVector Extent = DDGIAsset ? DDGIAsset->VolumeLocalExtent : FVector(100.0, 100.0, 100.0);
    const FBox LocalBox(-Extent, Extent);
    return FBoxSphereBounds(LocalBox.TransformBy(LocalToWorld));
}

void UMovableBakedGIVolumeComponent::SetBlendAlpha(float NewBlendAlpha)
{
    const float Clamped = FMath::Clamp(NewBlendAlpha, 0.0f, 1.0f);
    if (!FMath::IsNearlyEqual(BlendAlpha, Clamped, KINDA_SMALL_NUMBER))
    {
        BlendAlpha = Clamped;
        QueueRenderStateUpdate(false);
    }
}

void UMovableBakedGIVolumeComponent::SetStateAIndex(int32 NewStateAIndex)
{
    NewStateAIndex = FMath::Max(0, NewStateAIndex);
    if (StateAIndex != NewStateAIndex)
    {
        StateAIndex = NewStateAIndex;
        QueueRenderStateUpdate(true);
    }
}

void UMovableBakedGIVolumeComponent::SetStateBIndex(int32 NewStateBIndex)
{
    NewStateBIndex = FMath::Max(0, NewStateBIndex);
    if (StateBIndex != NewStateBIndex)
    {
        StateBIndex = NewStateBIndex;
        QueueRenderStateUpdate(true);
    }
}

void UMovableBakedGIVolumeComponent::ApplyAsset()
{
    QueueRenderStateUpdate(true);
}

bool UMovableBakedGIVolumeComponent::ValidateAsset(FText& OutMessage) const
{
    if (!DDGIAsset)
    {
        OutMessage = FText::FromString(TEXT("No DDGI asset assigned."));
        return false;
    }

    if (!DDGIAsset->ValidateAsset(OutMessage))
    {
        return false;
    }

    if (!DDGIAsset->IsStateIndexValid(StateAIndex))
    {
        OutMessage = FText::FromString(TEXT("State A has no valid DDGI data."));
        return false;
    }

    if (StateBIndex != StateAIndex && !DDGIAsset->IsStateIndexValid(StateBIndex))
    {
        OutMessage = FText::FromString(TEXT("State B has no valid DDGI data. Blend endpoint A will still work, but A/B blending needs a baked B state."));
        return false;
    }

    OutMessage = FText::FromString(TEXT("DDGI component and asset are valid."));
    return true;
}

void UMovableBakedGIVolumeComponent::NotifyAssetChanged()
{
    LastUploadedRuntimeHash = 0;
    QueueRenderStateUpdate(true);
}

void UMovableBakedGIVolumeComponent::NotifyBakeCompleted(int32 BakedStateIndex)
{
    LastUploadedRuntimeHash = 0;
    QueueRenderStateUpdate(true);
    RefreshViewportDebugProxy();
}

void UMovableBakedGIVolumeComponent::RefreshViewportDebugProxy()
{
    MarkRenderStateDirty();
}

bool UMovableBakedGIVolumeComponent::HasValidRuntimeState() const
{
    return DDGIAsset && DDGIAsset->IsStateIndexValid(StateAIndex);
}

FMatrix UMovableBakedGIVolumeComponent::GetWorldToVolumeNDC() const
{
    const FVector Extent = DDGIAsset ? DDGIAsset->VolumeLocalExtent : FVector(100.0, 100.0, 100.0);
    const FVector SafeExtent(
        FMath::Max(1.0, Extent.X),
        FMath::Max(1.0, Extent.Y),
        FMath::Max(1.0, Extent.Z));

    const FMatrix WorldToLocal = GetComponentTransform().ToInverseMatrixWithScale();
    const FScaleMatrix LocalToNDC(FVector(1.0 / SafeExtent.X, 1.0 / SafeExtent.Y, 1.0 / SafeExtent.Z));
    return WorldToLocal * LocalToNDC;
}

// A state may only be used if it was baked at the asset's current probe grid. ProbeCounts is asset-wide but
// each state stores its own atlas, so a state baked at a different grid - even the same total with a different
// X/Y/Z split, which the byte-size guard cannot catch - reads back scrambled through the current addressing.
// Zero = legacy/unknown (baked before BakedProbeCounts existed); those defer to the byte-size guard.
static bool MBGI_IsStateProbeLayoutCompatible(const FMBGIDDGIState* State, const FIntVector& ExpectedCounts)
{
    return !State || State->BakedProbeCounts == FIntVector::ZeroValue || State->BakedProbeCounts == ExpectedCounts;
}

bool UMovableBakedGIVolumeComponent::BuildRenderUploadPayload(FMBGIStaticDDGIUploadPayload& OutPayload) const
{
    if (!HasValidRuntimeState())
    {
        return false;
    }

    const FMBGIDDGIState* StateA = DDGIAsset->GetState(StateAIndex);
    const FMBGIDDGIState* StateB = DDGIAsset->GetState(StateBIndex);
    if (!StateA || !StateA->HasData())
    {
        return false;
    }

    const FIntVector ExpectedCounts = DDGIAsset->ProbeCounts;
    if (!MBGI_IsStateProbeLayoutCompatible(StateA, ExpectedCounts))
    {
        UE_LOG(LogMovableBakedGIVolumeComponent, Warning,
            TEXT("Static DDGI: state A '%s' (index %d) was baked at %dx%dx%d but the asset probe grid is now %dx%dx%d. Re-bake this state - GI is disabled until then."),
            *StateA->StateName.ToString(), StateAIndex,
            StateA->BakedProbeCounts.X, StateA->BakedProbeCounts.Y, StateA->BakedProbeCounts.Z,
            ExpectedCounts.X, ExpectedCounts.Y, ExpectedCounts.Z);
        return false;
    }

    OutPayload.IrradianceAtlasSize = DDGIAsset->GetIrradianceAtlasSize();
    OutPayload.DistanceAtlasSize = DDGIAsset->GetDistanceAtlasSize();
    OutPayload.IrradianceA = StateA->IrradianceData;
    OutPayload.DistanceA = StateA->DistanceData;
    OutPayload.ProbeOffsetData = StateA->ProbeOffsetData; // per-probe relocation (empty = grid)
    OutPayload.ProbeCount = DDGIAsset->GetProbeCount();

    uint32 Hash = 2166136261u;
    Hash = FCrc::MemCrc32(&DDGIAsset->DataHash, sizeof(DDGIAsset->DataHash), Hash);
    Hash = FCrc::MemCrc32(&StateAIndex, sizeof(StateAIndex), Hash);
    Hash = FCrc::MemCrc32(&StateBIndex, sizeof(StateBIndex), Hash);

    if (StateB && StateB->HasData() && StateBIndex != StateAIndex)
    {
        if (MBGI_IsStateProbeLayoutCompatible(StateB, ExpectedCounts))
        {
            OutPayload.IrradianceB = StateB->IrradianceData;
            OutPayload.DistanceB = StateB->DistanceData;
        }
        else
        {
            UE_LOG(LogMovableBakedGIVolumeComponent, Warning,
                TEXT("Static DDGI: state B '%s' (index %d) was baked at %dx%dx%d but the asset probe grid is now %dx%dx%d. Re-bake or reassign it - blend is disabled for now."),
                *StateB->StateName.ToString(), StateBIndex,
                StateB->BakedProbeCounts.X, StateB->BakedProbeCounts.Y, StateB->BakedProbeCounts.Z,
                ExpectedCounts.X, ExpectedCounts.Y, ExpectedCounts.Z);
        }
    }

    OutPayload.RuntimeHash = Hash;
    return true;
}

void UMovableBakedGIVolumeComponent::QueueRenderStateUpdate(bool bUploadResources)
{
    QueueRenderStateUpdateInternal(bUploadResources);
}

void UMovableBakedGIVolumeComponent::QueueRenderStateUpdateInternal(bool bUploadResources)
{
    if (!IsRegistered() || VolumeId == 0 || !HasValidRuntimeState())
    {
        QueueRenderStateRemove();
        return;
    }

    FText ValidationMessage;
    if (!DDGIAsset->ValidateAsset(ValidationMessage))
    {
        UE_LOG(LogMovableBakedGIVolumeComponent, Warning, TEXT("%s"), *ValidationMessage.ToString());
        QueueRenderStateRemove();
        return;
    }

    // Keep the runtime sky render target current (renders SkyMaterial, or clears it when off) so the
    // outside-volume fill samples the same sky the bake used.
    UpdateRuntimeSkyRenderTarget();

    TSharedPtr<FMBGIStaticDDGIUploadPayload, ESPMode::ThreadSafe> UploadPayload;
    FMBGIStaticDDGIUploadPayload TempPayload;
    if (bUploadResources && BuildRenderUploadPayload(TempPayload))
    {
        // Event-based uploads are cheap and deterministic. Do not suppress an explicit upload
        // solely because the hash matches: if an earlier RHI upload failed or resources were
        // released, Apply Asset / Bake Completed must be able to repair the runtime state.
        LastUploadedRuntimeHash = TempPayload.RuntimeHash != 0 ? TempPayload.RuntimeHash : 1;
        UploadPayload = MakeShared<FMBGIStaticDDGIUploadPayload, ESPMode::ThreadSafe>(MoveTemp(TempPayload));
    }

    FMBGIStaticDDGIRenderState State;
    State.VolumeId = VolumeId;
    State.RuntimeHash = LastUploadedRuntimeHash;
    State.Priority = Priority;
    State.SourceScene = GetWorld() ? GetWorld()->Scene : nullptr;
    State.ProbeCounts = DDGIAsset->ProbeCounts;
    State.IrradianceAtlasSize = DDGIAsset->GetIrradianceAtlasSize();
    State.DistanceAtlasSize = DDGIAsset->GetDistanceAtlasSize();
    State.IrradianceOctSize = DDGIAsset->IrradianceOctSize;
    State.DistanceOctSize = DDGIAsset->DistanceOctSize;
    State.MaxTraceDistanceCm = DDGIAsset->MaxTraceDistanceCm;

    // A layout-incompatible B is dropped from the blend (see BuildRenderUploadPayload); keep Params.w in sync
    // so the shader never treats it as present, even on non-resource updates.
    const bool bHasValidB = DDGIAsset->IsStateIndexValid(StateBIndex) && StateBIndex != StateAIndex
        && MBGI_IsStateProbeLayoutCompatible(DDGIAsset->GetState(StateBIndex), DDGIAsset->ProbeCounts);
    const float EffectiveBlendAlpha = bHasValidB ? FMath::Clamp(BlendAlpha, 0.0f, 1.0f) : 0.0f;
    State.Params = FVector4f(
        FMath::Max(0.0f, Intensity),
        1.0f,   // fixed normal bias (cm)
        0.0f,   // no view bias (stereo/VR-consistent)
        bHasValidB ? 1.0f : 0.0f);
    State.BlendParams = FVector4f(EffectiveBlendAlpha, 0.0f, 1.0f, 0.0f);

    // The legacy runtime "reject / bleed-boost / sky-reject / curve / probe-sharpness" distortion machinery is
    // gone - the runtime now shows the baked GI undistorted with standard trilinear probe blending.

    // Plugin sky fill: flat SkyColour * IntensityScale, faded out inside the box by ExcludeFromBoundingBox.
    State.SkyLightParams = FVector4f(
        FMath::Max(0.0f, SkyColor.R),
        FMath::Max(0.0f, SkyColor.G),
        FMath::Max(0.0f, SkyColor.B),
        FMath::Max(0.0f, SkyLightIntensityScale));
    State.SkyExcludeFromBox = FMath::Clamp(ExcludeFromBoundingBox, 0.0f, 1.0f);

    // When a sky material is used, the outside-volume fill samples this equirect texture by normal instead of
    // the flat Sky Colour. Invalid = flat fill.
    State.RuntimeSkyTexture = (bUseSkyMaterial && SkyRuntimeRT && SkyRuntimeRT->GetResource())
        ? SkyRuntimeRT->GetResource()->TextureRHI
        : nullptr;

    const FMatrix WorldToVolumeNDC = GetWorldToVolumeNDC();
    State.WorldToVolumeRow0 = MBGIStaticDDGIComponent::MakeMatrixColumnForShader(WorldToVolumeNDC, 0);
    State.WorldToVolumeRow1 = MBGIStaticDDGIComponent::MakeMatrixColumnForShader(WorldToVolumeNDC, 1);
    State.WorldToVolumeRow2 = MBGIStaticDDGIComponent::MakeMatrixColumnForShader(WorldToVolumeNDC, 2);

    ENQUEUE_RENDER_COMMAND(MBGI_SetStaticDDGIState)(
        [State, UploadPayload](FRHICommandListImmediate& RHICmdList)
        {
            FMovableBakedGIRenderer::SetVolumeState_RenderThread(State, UploadPayload);
        });
}

void UMovableBakedGIVolumeComponent::QueueRenderStateRemove()
{
    const uint32 Id = VolumeId;
    if (Id == 0)
    {
        return;
    }

    ENQUEUE_RENDER_COMMAND(MBGI_RemoveStaticDDGIState)(
        [Id](FRHICommandListImmediate& RHICmdList)
        {
            FMovableBakedGIRenderer::RemoveVolumeState_RenderThread(Id);
        });
}

void UMovableBakedGIVolumeComponent::GetActiveVolumes(TArray<UMovableBakedGIVolumeComponent*>& OutVolumes, const UWorld* World, bool bRequireValidAsset)
{
    OutVolumes.Reset();

    MBGIStaticDDGIComponent::GRegisteredVolumes.RemoveAll([](const TWeakObjectPtr<UMovableBakedGIVolumeComponent>& Existing)
    {
        return !Existing.IsValid();
    });

    for (const TWeakObjectPtr<UMovableBakedGIVolumeComponent>& WeakVolume : MBGIStaticDDGIComponent::GRegisteredVolumes)
    {
        UMovableBakedGIVolumeComponent* Volume = WeakVolume.Get();
        if (!Volume || (World && Volume->GetWorld() != World))
        {
            continue;
        }

        if (bRequireValidAsset && !Volume->HasValidRuntimeState())
        {
            continue;
        }

        OutVolumes.Add(Volume);
    }

    OutVolumes.Sort([](const UMovableBakedGIVolumeComponent& A, const UMovableBakedGIVolumeComponent& B)
    {
        return A.Priority > B.Priority;
    });
}

UMovableBakedGIVolumeComponent* UMovableBakedGIVolumeComponent::GetFirstActiveVolume(const UWorld* World)
{
    TArray<UMovableBakedGIVolumeComponent*> Volumes;
    GetActiveVolumes(Volumes, World, true);
    return Volumes.Num() > 0 ? Volumes[0] : nullptr;
}
