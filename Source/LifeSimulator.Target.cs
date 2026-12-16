using UnrealBuildTool;
public class LifeSimulatorTarget : TargetRules {
 public LifeSimulatorTarget(TargetInfo Target) : base(Target) {
 Type = TargetType.Game;
 DefaultBuildSettings = BuildSettingsVersion.V7;
 IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_8;
 ExtraModuleNames.Add("LifeSimulator");
 }
}
