// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class EXTemplate : ModuleRules
{
	public EXTemplate(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"EXTemplate",
			"EXTemplate/Variant_Platforming",
			"EXTemplate/Variant_Platforming/Animation",
			"EXTemplate/Variant_Combat",
			"EXTemplate/Variant_Combat/AI",
			"EXTemplate/Variant_Combat/Animation",
			"EXTemplate/Variant_Combat/Gameplay",
			"EXTemplate/Variant_Combat/Interfaces",
			"EXTemplate/Variant_Combat/UI",
			"EXTemplate/Variant_SideScrolling",
			"EXTemplate/Variant_SideScrolling/AI",
			"EXTemplate/Variant_SideScrolling/Gameplay",
			"EXTemplate/Variant_SideScrolling/Interfaces",
			"EXTemplate/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
