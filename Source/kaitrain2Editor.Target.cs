using UnrealBuildTool;
public class kaitrain2EditorTarget : TargetRules
{
    public kaitrain2EditorTarget(TargetInfo target) : base(target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("kaitrain2");
    }
}
