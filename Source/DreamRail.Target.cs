using UnrealBuildTool;
public class DreamRailTarget : TargetRules
{
    public DreamRailTarget(TargetInfo target) : base(target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("DreamRail");
    }
}
