using UnrealBuildTool;
using System.Collections.Generic;

public class ArcaneOpsTarget : TargetRules
{
	public ArcaneOpsTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V2;
		ExtraModuleNames.Add("ArcaneOps");
	}
}
