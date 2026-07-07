#include "MovableBakedGI.h"

#include "Interfaces/IPluginManager.h"
#include "Misc/Paths.h"
#include "MovableBakedGIRenderer.h"
#include "MovableBakedGIDxrBake.h"
#include "ShaderCore.h"

DEFINE_LOG_CATEGORY_STATIC(LogMovableBakedGIModule, Log, All);

namespace
{
    TUniquePtr<FMovableBakedGIRenderer> GStaticDDGIRenderer;
}

void FMovableBakedGIModule::StartupModule()
{
    const TSharedPtr<IPlugin> Plugin = IPluginManager::Get().FindPlugin(TEXT("MovableBakedGI"));
    if (Plugin.IsValid())
    {
        AddShaderSourceDirectoryMapping(TEXT("/Plugin/MovableBakedGI"), FPaths::Combine(Plugin->GetBaseDir(), TEXT("Shaders")));
    }

    FMovableBakedGIDxrBake::Initialize();

    GStaticDDGIRenderer = MakeUnique<FMovableBakedGIRenderer>();
    GStaticDDGIRenderer->Initialize();

    UE_LOG(LogMovableBakedGIModule, Log, TEXT("MovableBakedGI Static DDGI runtime loaded. Runtime uses DataAsset CPU data -> transient GPU atlases; no visible generated VolumeTextures and no polling."));
}

void FMovableBakedGIModule::ShutdownModule()
{
    if (GStaticDDGIRenderer)
    {
        GStaticDDGIRenderer->Deinitialize();
        GStaticDDGIRenderer.Reset();
    }

    FMovableBakedGIDxrBake::Shutdown();
}

IMPLEMENT_MODULE(FMovableBakedGIModule, MovableBakedGI)
