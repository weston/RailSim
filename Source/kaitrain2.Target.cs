using UnrealBuildTool;
public class kaitrain2Target : TargetRules
{
    public kaitrain2Target(TargetInfo target) : base(target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("kaitrain2");
    }
}
