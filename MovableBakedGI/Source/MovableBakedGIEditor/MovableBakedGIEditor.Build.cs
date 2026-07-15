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
            "InputCore",          // EKeys (LeftMouseButton) for the volume handle press-select
            "Slate",
            "SlateCore",
            "PropertyEditor",
            "EditorStyle",
            "AssetRegistry",
            "AssetTools",
            "Projects",
            "RenderCore",
            "RHI",
            "ImageWrapper",
            "ImageCore",          // FImage source for the BCn atlas compressor
            "TextureCompressor",  // ITextureCompressorModule::BuildTexture - encode atlases to BC6H (handles non-mult-of-4 sizes)
            "TextureBuildUtilities", // FTextureBuildMetadata type referenced by BuildTexture
            "MaterialBaking",     // IMaterialBakingModule - flatten material properties to average colors
            "MaterialUtilities"   // FMaterialUtilities::SupportsExport gate
        });
    }
}
