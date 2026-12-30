using UnrealBuildTool;
public class RooflineStarterTarget : TargetRules {
 public RooflineStarterTarget(TargetInfo Target) : base(Target) {
    Type=TargetType.Game;
    DefaultBuildSettings=BuildSettingsVersion.V8;
    IncludeOrderVersion=EngineIncludeOrderVersion.Unreal5_9;
    ExtraModuleNames.Add("RooflineStarter");
 }
}
