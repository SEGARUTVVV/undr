#ifdef CodeLock
class ActionInteractLockOnUndergroundHatch : ActionInteractBase {
    protected string lockState;
    protected UndergroundHatch currentTarget;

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

        if (hatch && player && hatch.IsConnected())
        {
            codelock = CodeLock.Cast(hatch.GetCodeLock());

            if (codelock) {
                bool isOwner = codelock.IsOwner(player.GetIdentity().GetId());
                bool isGuest = codelock.IsGuest(player.GetIdentity().GetId());

                if (codelock.GetLockState()) {
                    if (isOwner || isGuest) {
                        lockState = "Open Locked Door";
                    } else if (!codelock.HasNoOwner()) {
                        lockState = "Enter Passcode";
                    } else {
                        return false;
                    }
                } else {
                    lockState = "Set Passcode";
                }
                return true;
            }
        }
        return false;
    }

    override void OnStart(ActionData action_data) {
      super.OnStart(action_data);
      action_data.m_Player.GetCommand_Move().ForceStance(DayZPlayerConstants.STANCEMASK_CROUCH);
    }

    override void OnStartClient(ActionData action_data)
    {
        PlayerBase player = action_data.m_Player;
        PlayerIdentity identity = player.GetIdentity();
        EntityAI targetObject = EntityAI.Cast(action_data.m_Target.GetObject());
        UndergroundHatch hatch = UndergroundHatch.Cast(targetObject);
        CodeLock codelock;

        if (hatch)
        {
            codelock = CodeLock.Cast(hatch.GetCodeLock());

            if (codelock)
            {
                if (codelock.GetLockState()) {
                    if (!codelock.IsOwner(identity.GetId()) && !codelock.IsGuest(identity.GetId())) {
                        GetCLUIManager().ShowMenu(CLMENU.GUEST_CODE_MENU, ItemBase.Cast(targetObject));
                    }
                } else {
                    GetCLUIManager().ShowMenu(CLMENU.SET_CODE_MENU, ItemBase.Cast(targetObject));
                }
            }

        		if (Class.CastTo(hatch, targetObject.GetParent()))
            {
        				string cname;
        				vector pos,ori;
        				if ( hatch.GetBaseTempData(cname,pos,ori) )
                {
        					EntityAI tempbase = EntityAI.Cast(GetGame().CreateObject(cname,pos,true));
        					tempbase.SetOrientation(ori);
        				}
        		}
        }
    }

    override void OnStartServer(ActionData action_data) {
        PlayerBase player = action_data.m_Player;
        PlayerIdentity identity = player.GetIdentity();
        UndergroundHatch hatch = UndergroundHatch.Cast(action_data.m_Target.GetObject());
        CodeLock codelock;

        if (hatch) {
            codelock = CodeLock.Cast(hatch.GetCodeLock());

            if (codelock)
            {
                if (codelock.GetLockState()) {
                    if ((codelock.IsOwner(identity.GetId()) || codelock.IsGuest(identity.GetId())) && (hatch || Class.CastTo(hatch, action_data.m_Target.GetParent()))
                    {
                        GetCodeLockLogger().WriteLog("acceSS", action_data.m_Player.GetIdentity(), codelock.GetPosition());
                        hatch.TeleportToBase(player);
                    }
                }
            }
        }
    }
}
#endif
