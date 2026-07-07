using UnrealBuildTool;

public class MovableBakedGIEditor : ModuleRules
{
    public MovableBakedGIEditor(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new[]
        {
            "Core",
            "CoreUObject",
            "Engine",
            "MovableBakedGI"
        });

        PrivateDependencyModuleNames.AddRange(new[]
        {
            "UnrealEd",
            "Slate",
            "SlateCore",
            "PropertyEditor",
            "EditorStyle",
            "AssetRegistry",
            "Projects",
            "RenderCore",
            "RHI"
        });
    }
}
