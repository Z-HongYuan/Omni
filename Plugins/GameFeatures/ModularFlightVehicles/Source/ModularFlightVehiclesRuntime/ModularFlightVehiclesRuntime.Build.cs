// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class ModularFlightVehiclesRuntime : ModuleRules
{
	public ModularFlightVehiclesRuntime(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PrivateDependencyModuleNames.Add("Core");
	}
}
