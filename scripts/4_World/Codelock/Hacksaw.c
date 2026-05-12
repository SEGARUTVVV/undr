#ifdef CodeLock
modded class Hacksaw
{
    override void SetActions()
	{
		super.SetActions();

        AddAction(ActionDestroyCodeLockOnUB);
    }
}
#endif