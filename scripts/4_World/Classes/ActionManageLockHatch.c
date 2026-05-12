#ifdef CodeLock
class ActionManageLockOnUndergroundHatch : ActionInteractBase {
    protected string lockState;

    override void CreateConditionComponents() {
        m_ConditionItem = new CCINone;
        m_ConditionTarget = new CCTNone;
    }

    override string GetText() {
        return lockState;
    }

    override typename GetInputType() {
        return ContinuousInteractActionInput;
    }

    override bool HasProgress() {
        return false;
    }

    override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item) {
        UndergroundHatch hatch = UndergroundHatch.Cast(target.GetObject());
        CodeLock codelock;

        if (hatch && !hatch.IsOpened())
        {
            codelock = CodeLock.Cast(hatch.GetCodeLock());

            if (codelock) {
                bool isOwner = codelock.IsOwner(player.GetIdentity().GetId());
                bool isGuest = codelock.IsGuest(player.GetIdentity().GetId());

                if (codelock.GetLockState()) {
                    if (isOwner) {
                        lockState = "Manage Lock";
                        return true;
                    } else if (codelock.HasNoOwner()) {
                        lockState = "Claim Ownership";
                        return true;
                    }
                }
            }
        }
        return false;
    }

    override bool CanContinue(ActionData action_data) {
        return true;
    }

    override void OnStartClient(ActionData action_data) {
        PlayerBase player = action_data.m_Player;
        PlayerIdentity identity = player.GetIdentity();
        UndergroundHatch hatch = UndergroundHatch.Cast(action_data.m_Target.GetObject());
        CodeLock codelock;

        if (hatch)
        {
            codelock = CodeLock.Cast(hatch.GetCodeLock());

            if (codelock) {
                if (codelock.GetLockState()) {
                    if (codelock.IsOwner(identity.GetId())) {
                        GetCLUIManager().ShowMenu(CLMENU.ENTER_CODE_MENU, hatch);
                    } else if (codelock.HasNoOwner()) {
                        GetCLUIManager().ShowMenu(CLMENU.CLAIM_CODE_MENU, hatch);
                    }
                }
            }
        }
    }

    override void CreateAndSetupActionCallback(ActionData action_data) {
        super.CreateAndSetupActionCallback(action_data);
    }
}
#endif
