using UnrealBuildTool;
public class LifeSimulatorEditorTarget : TargetRules {
 public LifeSimulatorEditorTarget(TargetInfo Target) : base(Target) {
 Type = TargetType.Editor;
 DefaultBuildSettings = BuildSettingsVersion.V7;
 IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_8;
 ExtraModuleNames.Add("LifeSimulator");
 }
}
