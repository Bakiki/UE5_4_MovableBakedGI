#pragma once

#include "CoreMinimal.h"
#include "IDetailCustomization.h"

class UMovableBakedGIVolumeComponent;

class FMovableBakedGIVolumeComponentCustomization final : public IDetailCustomization
{
public:
    static TSharedRef<IDetailCustomization> MakeInstance();
    virtual void CustomizeDetails(IDetailLayoutBuilder& DetailBuilder) override;

private:
    FReply BakeStateA();
    FReply BakeStateB();
    FReply BakeNewState();
    FReply ApplyAsset();
    FReply ValidateAsset();
    UMovableBakedGIVolumeComponent* GetComponent() const;
    void Notify(const FText& Message, bool bSuccess) const;

private:
    TWeakObjectPtr<UMovableBakedGIVolumeComponent> SelectedComponent;
};
