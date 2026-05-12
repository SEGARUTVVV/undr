#ifdef CodeLock
class ActionLockAdminOnUB : ActionInteractBase {
    protected string lockState;

    override void CreateConditionComponents() {
        m_ConditionItem = new CCINone;
        m_ConditionTarget = new CCTNone;
    }

    override string GetText() {
        return lockState;
    }

    override bool IsInstant() {
        return true;
    }

    override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item) {
        UndergroundHatch undergroundbase = UndergroundHatch.Cast(target.GetObject());
        CodeLock codelock;

        if (undergroundbase && !undergroundbase.IsOpened()) {
            codelock = CodeLock.Cast(undergroundbase.GetCodeLock());
			string selection = undergroundbase.GetActionComponentName(target.GetComponentIndex());

            if (selection != "wall_interact") {
                return false;
            }

            if (codelock) 
			{
                if (codelock.GetLockState()) 
				{
                    if (GetCLPermissionManager().UserIsAdmin(player.GetIdentity().GetPlainId())) 
					{
                        lockState = "Admin Lock";
                        return true;
                    }
                }
            }
        }
        return false;
    }

    override void OnStartClient(ActionData action_data) 
	{
        PlayerBase player = action_data.m_Player;
        PlayerIdentity identity = player.GetIdentity();
        UndergroundHatch undergroundbase = UndergroundHatch.Cast(action_data.m_Target.GetObject());
        CodeLock codelock;

        if (undergroundbase) 
		{
            codelock = CodeLock.Cast(undergroundbase.GetCodeLock());

            if (codelock) 
			{
                if (codelock.GetLockState()) 
				{
                    if (GetCLPermissionManager().UserIsAdmin()) 
					{
                        GetCLUIManager().ShowMenu(CLMENU.ADMIN_CODE_MENU, undergroundbase);
                    }
                }
            }
        }
    }
}
#endif