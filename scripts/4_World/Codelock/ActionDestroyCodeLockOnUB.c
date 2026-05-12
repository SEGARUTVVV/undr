#ifdef CodeLock
class ActionDestroyCodeLockOnUBCB : ActionContinuousBaseCB 
{
    override void CreateActionComponent() 
	{
        // use config if available
        if (GetDayZGame().GetCodeLockConfig()) 
		{
            m_ActionData.m_ActionComponent = new CAContinuousRepeat((GetDayZGame().GetCodeLockConfig().GetGateRaidTime() * 60) / GetDayZGame().GetCodeLockConfig().GetIncrementAmount()); // config value to minutes
        } 
		else 
		{
            // server still verifies action time length
            super.CreateActionComponent();
        }
    }
}

class ActionDestroyCodeLockOnUB : ActionContinuousBase 
{
    protected int clHealth;
	protected float clmaxHealth;

    void ActionDestroyCodeLockOnUB() 
	{
        m_CallbackClass = ActionDestroyCodeLockOnUBCB;
        m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_DISASSEMBLE;
        m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT;
        m_SpecialtyWeight = UASoftSkillsWeight.ROUGH_MEDIUM;
        m_FullBody = true;
    }

    override void CreateConditionComponents() 
	{
        m_ConditionItem = new CCINonRuined;
        m_ConditionTarget = new CCTNone;
    }

    override string GetText() 
	{
		int healthPercentage = (clHealth / clmaxHealth) * 100;
        return "Destroy Codelock | HP: " + healthPercentage + "%";
    }

    override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item) 
	{
        UndergroundHatch undergroundbase = UndergroundHatch.Cast(target.GetObject());
        CodeLock codelock;
		
		clHealth = 0;
        clmaxHealth = 0;

        if (undergroundbase) 
		{
            Class.CastTo(codelock, undergroundbase.GetCodeLock());

            if (codelock && GetDayZGame().GetCodeLockConfig().CanRaidGates()) 
			{
                clHealth = codelock.GetSynchronizedHealth();
				clmaxHealth = codelock.GetMaxHealth("", "Health");
                return true;
            }
        }
        return false;
    }

    override void OnFinishProgressServer(ActionData action_data) 
	{
        if (!GetDayZGame().GetCodeLockConfig().CanRaidGates()) { return; }

        UndergroundHatch undergroundbase = UndergroundHatch.Cast(action_data.m_Target.GetObject());
		float raidIncrementAmount = clmaxHealth / GetDayZGame().GetCodeLockConfig().GetIncrementAmount();
        int toolDamage = GetDayZGame().GetCodeLockConfig().GetToolDamageonRaid();

        if (undergroundbase) 
		{
            CodeLock codelock = undergroundbase.GetCodeLock();

            if (codelock) 
			{
                codelock.AddHealth("", "Health", -raidIncrementAmount);

                float clHealth = codelock.GetHealth();

                codelock.SetSynchronizedHealth(clHealth);

                if (clHealth > 0) 
				{
                    GetCodeLockLogger().WriteLog("RAID", action_data.m_Player.GetIdentity(), codelock.GetPosition(), "", false, false, raidIncrementAmount, clHealth);
                } 
				else 
				{
                    codelock.UnlockServer(action_data.m_Player, undergroundbase);

                    if (GetDayZGame().GetCodeLockConfig().DeleteLockonRaid()) 
					{
                        codelock.Delete();
                    }
                    if (toolDamage > 0) 
					{
                        action_data.m_MainItem.DecreaseHealth(toolDamage, false);
                    }
                    GetCodeLockLogger().WriteLog("RAID", action_data.m_Player.GetIdentity(), codelock.GetPosition(), "", false, true);
                }
            }
        }
    }

    override string GetAdminLogMessage(ActionData action_data) 
	{
        return " destroyed CodeLock on " + action_data.m_Target.GetObject().GetDisplayName() + " at " + action_data.m_Player.GetPosition();
    }
}
#endif