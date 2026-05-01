using UnrealBuildTool;
using System.Collections.Generic;

public class ArcaneOpsEditorTarget : TargetRules
{
	public ArcaneOpsEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V2;
		ExtraModuleNames.Add("ArcaneOps");
	}
}
