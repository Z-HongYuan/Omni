using UnrealBuildTool;

public class TemplateRuntime : ModuleRules
{
	public TemplateRuntime(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"CoreUObject",
			"Engine",
			"AbilityExtension",
			"ExperienceSystem",
			"GameplayAbilities",
			"GameplayTags",
			"ModularGameplay",
			"ModularGameplayActors",
			"OmniGame"
		});

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"Core"
		});
	}
}
