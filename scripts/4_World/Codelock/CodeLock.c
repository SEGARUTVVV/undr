#ifdef CodeLock
modded class CodeLock  
{
    override void SetActions() 
	{
        super.SetActions();

        AddAction(ActionAttachCodeLockToUB);
    }
}
#endif