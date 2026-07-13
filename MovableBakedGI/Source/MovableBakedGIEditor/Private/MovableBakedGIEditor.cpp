#include "Editor/UnrealEdEngine.h"
#include "MBGIVolumeComponentVisualizer.h"
#include "Modules/ModuleManager.h"
#include "MovableBakedGIVolumeComponent.h"
#include "MovableBakedGIVolumeComponentCustomization.h"
#include "PropertyEditorModule.h"
#include "UnrealEdGlobals.h"

class FMovableBakedGIEditorModule final : public IModuleInterface
{
public:
    virtual void StartupModule() override
    {
        FPropertyEditorModule& PropertyEditor = FModuleManager::LoadModuleChecked<FPropertyEditorModule>("PropertyEditor");
        PropertyEditor.RegisterCustomClassLayout(
            UMovableBakedGIVolumeComponent::StaticClass()->GetFName(),
            FOnGetDetailCustomizationInstance::CreateStatic(&FMovableBakedGIVolumeComponentCustomization::MakeInstance));
        PropertyEditor.NotifyCustomizationModuleChanged();

        // Draggable box handles for resizing the DDGI volume in the viewport.
        if (GUnrealEd)
        {
            TSharedPtr<FMBGIVolumeComponentVisualizer> Visualizer = MakeShared<FMBGIVolumeComponentVisualizer>();
            GUnrealEd->RegisterComponentVisualizer(UMovableBakedGIVolumeComponent::StaticClass()->GetFName(), Visualizer);
            Visualizer->OnRegister();
        }
    }

    virtual void ShutdownModule() override
    {
        if (GUnrealEd)
        {
            GUnrealEd->UnregisterComponentVisualizer(UMovableBakedGIVolumeComponent::StaticClass()->GetFName());
        }

        if (FModuleManager::Get().IsModuleLoaded("PropertyEditor"))
        {
            FPropertyEditorModule& PropertyEditor = FModuleManager::GetModuleChecked<FPropertyEditorModule>("PropertyEditor");
            PropertyEditor.UnregisterCustomClassLayout(UMovableBakedGIVolumeComponent::StaticClass()->GetFName());
            PropertyEditor.NotifyCustomizationModuleChanged();
        }
    }
};

IMPLEMENT_MODULE(FMovableBakedGIEditorModule, MovableBakedGIEditor)
