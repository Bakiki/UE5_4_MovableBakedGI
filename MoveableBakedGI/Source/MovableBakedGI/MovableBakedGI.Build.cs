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

        // Renderer is depended on for the public SceneViewExtension hook and the (Internal, but
        // binary-engine-shipped) FPostProcessingInputs / scene-texture uniform buffer. Depending on
        // Renderer automatically exposes its Public and Internal include folders, so no manual
        // PrivateIncludePaths into Renderer/Private or Renderer/Internal are needed. The runtime
        // module must never include Renderer/Private headers (they are absent from binary engines).
        PrivateDependencyModuleNames.AddRange(new[]
        {
            "Projects",
            "RenderCore",
            "RHI",
            "Renderer"
        });
    }
}
