// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class ArenaAscend : ModuleRules
{
	public ArenaAscend(ReadOnlyTargetRules target) : base(target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(
			new string[]
			{
				"Core",
				"CoreUObject",
				"Engine",
				"InputCore",
				"EnhancedInput",
				"GameplayAbilities",
				"GameplayTags",
				"GameplayTasks",
				"CommonUI",
				"UMG",
				"DeveloperSettings"
			}
		);

		PrivateDependencyModuleNames.Add("SlateCore");
	}
}
