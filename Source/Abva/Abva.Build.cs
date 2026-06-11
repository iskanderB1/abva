// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;
using System.IO;
public class Abva : ModuleRules
{
	public Abva(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(
			new string[] { "Core", "CoreUObject", "Engine", 
				"AIModule",
				"InputCore", "EnhancedInput", 
				"UMG", "Slate", "SlateCore", 
				"RenderCore", "Renderer", "RHI", "Projects" });

        PrivateIncludePaths.AddRange(
			new string[] {
        Path.Combine(GetModuleDirectory("Renderer"), "Private"),
        Path.Combine(GetModuleDirectory("Renderer"), "Internal")});
    }
}
