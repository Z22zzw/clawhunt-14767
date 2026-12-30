using UnrealBuildTool;
public class RooflineStarterEditorTarget : TargetRules {
 public RooflineStarterEditorTarget(TargetInfo Target) : base(Target) {
    Type=TargetType.Editor;
    DefaultBuildSettings=BuildSettingsVersion.V8;
    IncludeOrderVersion=EngineIncludeOrderVersion.Unreal5_9;
    ExtraModuleNames.Add("RooflineStarter");
 }
}
