#pragma once

#include "CoreMinimal.h"

class UMBGIDDGIBakeSettings;
class UMovableBakedGIVolumeComponent;

class FMovableBakedGIVolumeBaker
{
public:
    static bool BakeState(UMovableBakedGIVolumeComponent* Component, int32 StateIndex, const UMBGIDDGIBakeSettings* BakeSettings, FText& OutMessage);
};
