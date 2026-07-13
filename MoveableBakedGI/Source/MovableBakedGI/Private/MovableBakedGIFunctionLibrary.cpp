#include "MovableBakedGIFunctionLibrary.h"

#include "Engine/World.h"
#include "HAL/IConsoleManager.h"
#include "MovableBakedGIVolumeComponent.h"

namespace MBGIFunctionLibrary
{
    static void SetConsoleVariableInt(const TCHAR* Name, int32 Value)
    {
        if (IConsoleVariable* Variable = IConsoleManager::Get().FindConsoleVariable(Name))
        {
            Variable->Set(Value, ECVF_SetByConsole);
        }
    }

    static int32 GetConsoleVariableInt(const TCHAR* Name, int32 Fallback)
    {
        if (IConsoleVariable* Variable = IConsoleManager::Get().FindConsoleVariable(Name))
        {
            return Variable->GetInt();
        }
        return Fallback;
    }
}

int32 UMovableBakedGIFunctionLibrary::UploadStaticDDGIRenderData(UObject* WorldContextObject)
{
    UWorld* World = WorldContextObject ? WorldContextObject->GetWorld() : nullptr;

    TArray<UMovableBakedGIVolumeComponent*> ActiveVolumes;
    UMovableBakedGIVolumeComponent::GetActiveVolumes(ActiveVolumes, World, true);

    for (UMovableBakedGIVolumeComponent* Volume : ActiveVolumes)
    {
        if (Volume)
        {
            Volume->QueueRenderStateUpdate(true);
        }
    }

    return ActiveVolumes.Num();
}

void UMovableBakedGIFunctionLibrary::SetStaticDDGIEnabled(bool bEnable)
{
    MBGIFunctionLibrary::SetConsoleVariableInt(TEXT("r.MovableBakedGI.Enable"), bEnable ? 1 : 0);
}

bool UMovableBakedGIFunctionLibrary::IsStaticDDGIEnabled()
{
    return MBGIFunctionLibrary::GetConsoleVariableInt(TEXT("r.MovableBakedGI.Enable"), 1) != 0;
}

void UMovableBakedGIFunctionLibrary::EnableStaticDDGIPluginGIMode(bool bEnable)
{
    SetStaticDDGIEnabled(bEnable);
    MBGIFunctionLibrary::SetConsoleVariableInt(TEXT("r.DynamicGlobalIlluminationMethod"), bEnable ? 3 : 0);
}

bool UMovableBakedGIFunctionLibrary::IsProjectUsingPluginGI()
{
    return MBGIFunctionLibrary::GetConsoleVariableInt(TEXT("r.DynamicGlobalIlluminationMethod"), 0) == 3;
}
