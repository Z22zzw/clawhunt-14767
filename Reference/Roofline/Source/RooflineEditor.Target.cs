using UnrealBuildTool;
public class RooflineEditorTarget : TargetRules {
 public RooflineEditorTarget(TargetInfo Target) : base(Target) {
    Type=TargetType.Editor;
    DefaultBuildSettings=BuildSettingsVersion.V8;
    IncludeOrderVersion=EngineIncludeOrderVersion.Unreal5_9;
    ExtraModuleNames.Add("Roofline");
 }
}
