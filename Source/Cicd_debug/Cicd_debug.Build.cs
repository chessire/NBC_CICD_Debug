// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Cicd_debug : ModuleRules
{
	public Cicd_debug(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput" });
    }
}
