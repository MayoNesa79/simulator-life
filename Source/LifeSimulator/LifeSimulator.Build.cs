using UnrealBuildTool;
public class LifeSimulator : ModuleRules {
 public LifeSimulator(ReadOnlyTargetRules Target) : base(Target) {
 PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
 PublicDependencyModuleNames.AddRange(new[]{"Core","CoreUObject","Engine","InputCore","EnhancedInput","UMG","AnimGraphRuntime","AnimationCore","Slate","SlateCore"});
 }
}
