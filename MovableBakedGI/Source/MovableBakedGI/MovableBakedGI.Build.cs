using System.IO;
using UnrealBuildTool;

public class MovableBakedGI : ModuleRules
{
    public MovableBakedGI(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new[]
        {
            "Core",
            "CoreUObject",
            "Engine"
        });

        PrivateDependencyModuleNames.AddRange(new[]
        {
            "Projects",
            "RenderCore",
            "RHI",
            "Renderer"
        });

        string RendererPath = Path.Combine(EngineDirectory, "Source/Runtime/Renderer");
        PrivateIncludePaths.AddRange(new[]
        {
            Path.Combine(RendererPath, "Private"),
            Path.Combine(RendererPath, "Internal")
        });
    }
}
