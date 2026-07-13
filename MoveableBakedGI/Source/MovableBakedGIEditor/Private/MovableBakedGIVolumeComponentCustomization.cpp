#include "MovableBakedGIVolumeComponentCustomization.h"

#include "DetailCategoryBuilder.h"
#include "DetailLayoutBuilder.h"
#include "DetailWidgetRow.h"
#include "MBGIStaticDDGIAsset.h"
#include "MBGIDDGIBakeSettings.h"
#include "MovableBakedGIVolumeBaker.h"
#include "MovableBakedGIVolumeComponent.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SUniformGridPanel.h"
#include "Widgets/Text/STextBlock.h"
#include "Framework/Notifications/NotificationManager.h"
#include "Widgets/Notifications/SNotificationList.h"

#define LOCTEXT_NAMESPACE "MovableBakedGIVolumeComponentCustomization"

TSharedRef<IDetailCustomization> FMovableBakedGIVolumeComponentCustomization::MakeInstance()
{
    return MakeShared<FMovableBakedGIVolumeComponentCustomization>();
}

void FMovableBakedGIVolumeComponentCustomization::CustomizeDetails(IDetailLayoutBuilder& DetailBuilder)
{
    TArray<TWeakObjectPtr<UObject>> Objects;
    DetailBuilder.GetObjectsBeingCustomized(Objects);
    for (const TWeakObjectPtr<UObject>& Object : Objects)
    {
        if (UMovableBakedGIVolumeComponent* Component = Cast<UMovableBakedGIVolumeComponent>(Object.Get()))
        {
            SelectedComponent = Component;
            break;
        }
    }

    IDetailCategoryBuilder& Category = DetailBuilder.EditCategory("Static DDGI", LOCTEXT("StaticDDGI", "Static DDGI"));
    Category.AddCustomRow(LOCTEXT("StaticDDGIActions", "Static DDGI Actions"))
    .WholeRowContent()
    [
        SNew(SUniformGridPanel)
        .SlotPadding(2.0f)
        + SUniformGridPanel::Slot(0, 0)
        [
            SNew(SButton)
            .Text(LOCTEXT("BakeStateA", "Bake State A"))
            .OnClicked(this, &FMovableBakedGIVolumeComponentCustomization::BakeStateA)
        ]
        + SUniformGridPanel::Slot(1, 0)
        [
            SNew(SButton)
            .Text(LOCTEXT("BakeStateB", "Bake State B"))
            .OnClicked(this, &FMovableBakedGIVolumeComponentCustomization::BakeStateB)
        ]
        + SUniformGridPanel::Slot(2, 0)
        [
            SNew(SButton)
            .Text(LOCTEXT("BakeNewState", "Bake New State"))
            .OnClicked(this, &FMovableBakedGIVolumeComponentCustomization::BakeNewState)
        ]
        + SUniformGridPanel::Slot(0, 1)
        [
            SNew(SButton)
            .Text(LOCTEXT("ApplyAsset", "Apply Asset"))
            .OnClicked(this, &FMovableBakedGIVolumeComponentCustomization::ApplyAsset)
        ]
        + SUniformGridPanel::Slot(1, 1)
        [
            SNew(SButton)
            .Text(LOCTEXT("ValidateAsset", "Validate Asset"))
            .OnClicked(this, &FMovableBakedGIVolumeComponentCustomization::ValidateAsset)
        ]
        + SUniformGridPanel::Slot(2, 1)
        [
            SNew(STextBlock)
            .Text(LOCTEXT("DebugHelp", "Debug: r.MovableBakedGI.Debug 1..11"))
        ]
    ];

    if (UMovableBakedGIVolumeComponent* Component = GetComponent())
    {
        if (Component->DDGIAsset)
        {
            TArray<UObject*> ExternalAssets;
            ExternalAssets.Add(Component->DDGIAsset);

            IDetailCategoryBuilder& AssetLayoutCategory = DetailBuilder.EditCategory(
                "Static DDGI Asset Layout",
                LOCTEXT("StaticDDGIAssetLayout", "Static DDGI Asset Layout"));

            AssetLayoutCategory.AddExternalObjectProperty(
                ExternalAssets,
                GET_MEMBER_NAME_CHECKED(UMBGIStaticDDGIAsset, VolumeLocalExtent),
                EPropertyLocation::Default,
                FAddPropertyParams());

            AssetLayoutCategory.AddExternalObjectProperty(
                ExternalAssets,
                GET_MEMBER_NAME_CHECKED(UMBGIStaticDDGIAsset, ProbeCounts),
                EPropertyLocation::Default,
                FAddPropertyParams());

            AssetLayoutCategory.AddExternalObjectProperty(
                ExternalAssets,
                GET_MEMBER_NAME_CHECKED(UMBGIStaticDDGIAsset, IrradianceOctSize),
                EPropertyLocation::Advanced,
                FAddPropertyParams());

            AssetLayoutCategory.AddExternalObjectProperty(
                ExternalAssets,
                GET_MEMBER_NAME_CHECKED(UMBGIStaticDDGIAsset, DistanceOctSize),
                EPropertyLocation::Advanced,
                FAddPropertyParams());

            AssetLayoutCategory.AddExternalObjectProperty(
                ExternalAssets,
                GET_MEMBER_NAME_CHECKED(UMBGIStaticDDGIAsset, MaxTraceDistanceCm),
                EPropertyLocation::Advanced,
                FAddPropertyParams());
        }
        else
        {
            IDetailCategoryBuilder& AssetLayoutCategory = DetailBuilder.EditCategory(
                "Static DDGI Asset Layout",
                LOCTEXT("StaticDDGIAssetLayout", "Static DDGI Asset Layout"));

            AssetLayoutCategory.AddCustomRow(LOCTEXT("NoDDGIAsset", "No DDGI Asset"))
            .WholeRowContent()
            [
                SNew(STextBlock)
                .Text(LOCTEXT("AssignDDGIAssetFirst", "Assign a DDGI Asset first. VolumeLocalExtent is stored on the asset, not on the runtime component."))
            ];
        }

#if WITH_EDITORONLY_DATA
        IDetailCategoryBuilder& BakeSettingsCategory = DetailBuilder.EditCategory(
            "Static DDGI Bake Settings",
            LOCTEXT("StaticDDGIBakeSettings", "Static DDGI Bake Settings"));

        if (Component->BakeSettings)
        {
            TArray<UObject*> ExternalBakeSettings;
            ExternalBakeSettings.Add(Component->BakeSettings);

            BakeSettingsCategory.AddExternalObjectProperty(
                ExternalBakeSettings,
                GET_MEMBER_NAME_CHECKED(UMBGIDDGIBakeSettings, BakeBackend),
                EPropertyLocation::Default,
                FAddPropertyParams());

            BakeSettingsCategory.AddExternalObjectProperty(
                ExternalBakeSettings,
                GET_MEMBER_NAME_CHECKED(UMBGIDDGIBakeSettings, DxrRaysPerProbe),
                EPropertyLocation::Default,
                FAddPropertyParams());

            BakeSettingsCategory.AddExternalObjectProperty(
                ExternalBakeSettings,
                GET_MEMBER_NAME_CHECKED(UMBGIDDGIBakeSettings, DxrBounceCount),
                EPropertyLocation::Default,
                FAddPropertyParams());

            BakeSettingsCategory.AddExternalObjectProperty(
                ExternalBakeSettings,
                GET_MEMBER_NAME_CHECKED(UMBGIDDGIBakeSettings, bExcludeSkeletalMeshesFromDxrBake),
                EPropertyLocation::Default,
                FAddPropertyParams());

            BakeSettingsCategory.AddExternalObjectProperty(
                ExternalBakeSettings,
                GET_MEMBER_NAME_CHECKED(UMBGIDDGIBakeSettings, RaysPerProbe),
                EPropertyLocation::Advanced,
                FAddPropertyParams());

            BakeSettingsCategory.AddExternalObjectProperty(
                ExternalBakeSettings,
                GET_MEMBER_NAME_CHECKED(UMBGIDDGIBakeSettings, BounceCount),
                EPropertyLocation::Advanced,
                FAddPropertyParams());

            BakeSettingsCategory.AddExternalObjectProperty(
                ExternalBakeSettings,
                GET_MEMBER_NAME_CHECKED(UMBGIDDGIBakeSettings, RandomSeed),
                EPropertyLocation::Advanced,
                FAddPropertyParams());

            BakeSettingsCategory.AddExternalObjectProperty(
                ExternalBakeSettings,
                GET_MEMBER_NAME_CHECKED(UMBGIDDGIBakeSettings, EnvironmentIntensity),
                EPropertyLocation::Advanced,
                FAddPropertyParams());

            BakeSettingsCategory.AddExternalObjectProperty(
                ExternalBakeSettings,
                GET_MEMBER_NAME_CHECKED(UMBGIDDGIBakeSettings, DirectLightIntensityScale),
                EPropertyLocation::Advanced,
                FAddPropertyParams());

            BakeSettingsCategory.AddExternalObjectProperty(
                ExternalBakeSettings,
                GET_MEMBER_NAME_CHECKED(UMBGIDDGIBakeSettings, FallbackAlbedo),
                EPropertyLocation::Advanced,
                FAddPropertyParams());

            BakeSettingsCategory.AddExternalObjectProperty(
                ExternalBakeSettings,
                GET_MEMBER_NAME_CHECKED(UMBGIDDGIBakeSettings, IrradianceAngularFilterPasses),
                EPropertyLocation::Advanced,
                FAddPropertyParams());

            BakeSettingsCategory.AddExternalObjectProperty(
                ExternalBakeSettings,
                GET_MEMBER_NAME_CHECKED(UMBGIDDGIBakeSettings, IrradianceAngularFilterStrength),
                EPropertyLocation::Advanced,
                FAddPropertyParams());

            BakeSettingsCategory.AddExternalObjectProperty(
                ExternalBakeSettings,
                GET_MEMBER_NAME_CHECKED(UMBGIDDGIBakeSettings, IrradianceClamp),
                EPropertyLocation::Advanced,
                FAddPropertyParams());

            BakeSettingsCategory.AddExternalObjectProperty(
                ExternalBakeSettings,
                GET_MEMBER_NAME_CHECKED(UMBGIDDGIBakeSettings, FireflyLuminanceClamp),
                EPropertyLocation::Advanced,
                FAddPropertyParams());

            BakeSettingsCategory.AddExternalObjectProperty(
                ExternalBakeSettings,
                GET_MEMBER_NAME_CHECKED(UMBGIDDGIBakeSettings, ProbeCaptureProbesPerEditorTick),
                EPropertyLocation::Advanced,
                FAddPropertyParams());

            BakeSettingsCategory.AddExternalObjectProperty(
                ExternalBakeSettings,
                GET_MEMBER_NAME_CHECKED(UMBGIDDGIBakeSettings, bValidateBakeOutput),
                EPropertyLocation::Advanced,
                FAddPropertyParams());

            BakeSettingsCategory.AddExternalObjectProperty(
                ExternalBakeSettings,
                GET_MEMBER_NAME_CHECKED(UMBGIDDGIBakeSettings, bLogBakeStats),
                EPropertyLocation::Advanced,
                FAddPropertyParams());

            BakeSettingsCategory.AddExternalObjectProperty(
                ExternalBakeSettings,
                GET_MEMBER_NAME_CHECKED(UMBGIDDGIBakeSettings, bWriteBakeStatsJson),
                EPropertyLocation::Advanced,
                FAddPropertyParams());
        }
        else
        {
            BakeSettingsCategory.AddCustomRow(LOCTEXT("NoBakeSettings", "No Bake Settings"))
            .WholeRowContent()
            [
                SNew(STextBlock)
                .Text(LOCTEXT("AssignBakeSettings", "Optional: create a MBGIDDGIBakeSettings Data Asset and assign it to the Bake Settings field. Phase A defaults to CPU Reference Scene Trace. Editor DXR is visible but intentionally blocked until the UE 5.4 DXR adapter is implemented against validated API."))
            ];
        }
#endif
    }
}

UMovableBakedGIVolumeComponent* FMovableBakedGIVolumeComponentCustomization::GetComponent() const
{
    return SelectedComponent.Get();
}

void FMovableBakedGIVolumeComponentCustomization::Notify(const FText& Message, bool bSuccess) const
{
    FNotificationInfo Info(Message);
    Info.ExpireDuration = bSuccess ? 4.0f : 8.0f;
    Info.bUseSuccessFailIcons = true;
    TSharedPtr<SNotificationItem> Item = FSlateNotificationManager::Get().AddNotification(Info);
    if (Item.IsValid())
    {
        Item->SetCompletionState(bSuccess ? SNotificationItem::CS_Success : SNotificationItem::CS_Fail);
    }
}

static const UMBGIDDGIBakeSettings* GetEditorBakeSettings(const UMovableBakedGIVolumeComponent* Component)
{
#if WITH_EDITORONLY_DATA
    return Component ? Component->BakeSettings.Get() : nullptr;
#else
    return nullptr;
#endif
}

FReply FMovableBakedGIVolumeComponentCustomization::BakeStateA()
{
    FText Message;
    UMovableBakedGIVolumeComponent* Component = GetComponent();
    const bool bSuccess = FMovableBakedGIVolumeBaker::BakeState(Component, Component ? Component->StateAIndex : 0, GetEditorBakeSettings(Component), Message);
    Notify(Message, bSuccess);
    return FReply::Handled();
}

FReply FMovableBakedGIVolumeComponentCustomization::BakeStateB()
{
    FText Message;
    UMovableBakedGIVolumeComponent* Component = GetComponent();
    const bool bSuccess = FMovableBakedGIVolumeBaker::BakeState(Component, Component ? Component->StateBIndex : 1, GetEditorBakeSettings(Component), Message);
    Notify(Message, bSuccess);
    return FReply::Handled();
}

FReply FMovableBakedGIVolumeComponentCustomization::BakeNewState()
{
    FText Message;
    UMovableBakedGIVolumeComponent* Component = GetComponent();
    const int32 NewIndex = (Component && Component->DDGIAsset) ? Component->DDGIAsset->StateAssets.Num() : INDEX_NONE;
    const bool bSuccess = FMovableBakedGIVolumeBaker::BakeState(Component, NewIndex, GetEditorBakeSettings(Component), Message);
    Notify(Message, bSuccess);
    return FReply::Handled();
}

FReply FMovableBakedGIVolumeComponentCustomization::ApplyAsset()
{
    if (UMovableBakedGIVolumeComponent* Component = GetComponent())
    {
        Component->ApplyAsset();
        Notify(LOCTEXT("AppliedAsset", "Static DDGI asset uploaded to runtime resources."), true);
    }
    return FReply::Handled();
}

FReply FMovableBakedGIVolumeComponentCustomization::ValidateAsset()
{
    FText Message;
    bool bSuccess = false;
    if (UMovableBakedGIVolumeComponent* Component = GetComponent())
    {
        bSuccess = Component->ValidateAsset(Message);
    }
    else
    {
        Message = LOCTEXT("NoComponent", "No Static DDGI component selected.");
    }
    Notify(Message, bSuccess);
    return FReply::Handled();
}

#undef LOCTEXT_NAMESPACE
