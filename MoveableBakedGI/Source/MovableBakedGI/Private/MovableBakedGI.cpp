#include "MovableBakedGI.h"

#include "Engine/Engine.h"
#include "Interfaces/IPluginManager.h"
#include "Misc/CoreDelegates.h"
#include "Misc/Paths.h"
#include "MovableBakedGIRenderer.h"
#include "MovableBakedGIDxrBake.h"
#include "ShaderCore.h"

DEFINE_LOG_CATEGORY_STATIC(LogMovableBakedGIModule, Log, All);

namespace
{
    TUniquePtr<FMovableBakedGIRenderer> GStaticDDGIRenderer;
    FDelegateHandle GPostEngineInitHandle;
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

    // The SceneViewExtension registers into GEngine->ViewExtensions, so it must not be created until
    // the engine exists. This runtime module loads at PostConfigInit (before GEngine), so defer the
    // registration to OnPostEngineInit. If the engine is already up (e.g. hot reload), register now.
    if (GEngine)
    {
        GStaticDDGIRenderer->Initialize();
    }
    else
    {
        GPostEngineInitHandle = FCoreDelegates::OnPostEngineInit.AddLambda([]()
        {
            if (GStaticDDGIRenderer)
            {
                GStaticDDGIRenderer->Initialize();
            }
        });
    }

    UE_LOG(LogMovableBakedGIModule, Log, TEXT("MovableBakedGI Static DDGI runtime loaded. Runtime uses DataAsset CPU data -> transient GPU atlases; no visible generated VolumeTextures and no polling."));
}

void FMovableBakedGIModule::ShutdownModule()
{
    if (GPostEngineInitHandle.IsValid())
    {
        FCoreDelegates::OnPostEngineInit.Remove(GPostEngineInitHandle);
        GPostEngineInitHandle.Reset();
    }

    if (GStaticDDGIRenderer)
    {
        GStaticDDGIRenderer->Deinitialize();
        GStaticDDGIRenderer.Reset();
    }

    FMovableBakedGIDxrBake::Shutdown();
}

IMPLEMENT_MODULE(FMovableBakedGIModule, MovableBakedGI)
