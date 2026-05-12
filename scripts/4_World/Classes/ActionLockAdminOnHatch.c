#ifdef CodeLock
class ActionLockAdminOnUndergroundHatch : ActionInteractBase
{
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

    override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
    {
        UndergroundHatch hatch = UndergroundHatch.Cast(target.GetObject());
        CodeLock codelock;

        if (hatch)
        {
            codelock = CodeLock.Cast(hatch.GetCodeLock());

            if (codelock) {
                if (codelock.GetLockState()) {
                    if (GetCLPermissionManager().UserIsAdmin(player.GetIdentity().GetPlainId())) {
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
        UndergroundHatch hatch = UndergroundHatch.Cast(action_data.m_Target.GetObject());
        CodeLock codelock;

        if (hatch)
        {
            codelock = CodeLock.Cast(hatch.GetCodeLock());

            if (codelock) {
                if (codelock.GetLockState()) {
                    if (GetCLPermissionManager().UserIsAdmin()) {
                        GetCLUIManager().ShowMenu(CLMENU.ADMIN_CODE_MENU, hatch);
                    }
                }
            }
        }
    }
}
#endif
