#ifdef CodeLock
modded class CodeLockServerRPC : PluginBase
{
    override void OpenTarget(ItemBase target) {
        UndergroundHatch undergroundbase = UndergroundHatch.Cast(target);

        if (undergroundbase) {
            undergroundbase.IsOpen();
        }
		super.OpenTarget(target);
	}	
};
#endif