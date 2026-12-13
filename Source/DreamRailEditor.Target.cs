using UnrealBuildTool;
public class DreamRailEditorTarget : TargetRules
{
    public DreamRailEditorTarget(TargetInfo target) : base(target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("DreamRail");
    }
}
