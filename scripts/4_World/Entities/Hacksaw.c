modded class Hacksaw
{
    override void SetActions()
	   {
		     super.SetActions();
         #ifdef CodeLock
          AddAction(ActionDestroyCodeLockOnUndergroundHatch);
         #endif
     }
}
