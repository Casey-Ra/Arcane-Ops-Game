using UnrealBuildTool;
using System.Collections.Generic;

public class ArcaneOpsEditorTarget : TargetRules
{
	public ArcaneOpsEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_6;
		CppStandard = CppStandardVersion.Cpp20;
		ExtraModuleNames.Add("ArcaneOps");
	}
}
