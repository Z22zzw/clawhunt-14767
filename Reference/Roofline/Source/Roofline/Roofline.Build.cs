using UnrealBuildTool;
public class Roofline : ModuleRules {
 public Roofline(ReadOnlyTargetRules Target) : base(Target) {
    PCHUsage=PCHUsageMode.UseExplicitOrSharedPCHs;
    PublicDependencyModuleNames.AddRange(new string[]{"Core","CoreUObject","Engine","InputCore"});
 }
}
