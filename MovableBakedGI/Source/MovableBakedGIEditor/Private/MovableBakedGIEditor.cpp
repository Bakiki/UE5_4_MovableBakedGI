#include "Modules/ModuleManager.h"
#include "MovableBakedGIVolumeComponent.h"
#include "MovableBakedGIVolumeComponentCustomization.h"
#include "PropertyEditorModule.h"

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
    }

    virtual void ShutdownModule() override
    {
        if (FModuleManager::Get().IsModuleLoaded("PropertyEditor"))
        {
            FPropertyEditorModule& PropertyEditor = FModuleManager::GetModuleChecked<FPropertyEditorModule>("PropertyEditor");
            PropertyEditor.UnregisterCustomClassLayout(UMovableBakedGIVolumeComponent::StaticClass()->GetFName());
            PropertyEditor.NotifyCustomizationModuleChanged();
        }
    }
};

IMPLEMENT_MODULE(FMovableBakedGIEditorModule, MovableBakedGIEditor)
