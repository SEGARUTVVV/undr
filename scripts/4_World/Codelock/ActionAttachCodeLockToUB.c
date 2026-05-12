#ifdef CodeLock
class ActionAttachCodeLockToUB : ActionSingleUseBase 
{
    override void CreateConditionComponents() 
	{
        m_ConditionItem = new CCINonRuined;
        m_ConditionTarget = new CCTNone;
    }

    override string GetText() 
	{
        return "Attach Codelock";
    }
	
	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item) 
	{
        UndergroundHatch undergroundbase = UndergroundHatch.Cast(target.GetObject());

        if (undergroundbase) 
		{
            if (!GetDayZGame().GetCodeLockConfig().CanAttachToGates()) 
			{
                return false;
            }
            if (!undergroundbase.IsCodeLocked()) 
			{
                return true;
            }
        }
        return false; 
    }
	
	override void OnExecuteClient(ActionData action_data) 
	{
        UndergroundHatch undergroundbase = UndergroundHatch.Cast(action_data.m_Target.GetObject());
        PlayerBase player = action_data.m_Player;

		ClearInventoryReservationEx(action_data);

        if (undergroundbase) 
		{
            InventorySlots slots = new InventorySlots;
            int slotID = slots.GetSlotIdFromString(CLConst.clAttachment);

            action_data.m_Player.PredictiveTakeEntityToTargetAttachmentEx(undergroundbase, action_data.m_MainItem, slotID);
            GetCLUIManager().ShowMenu(CLMENU.SET_CODE_MENU, undergroundbase);
        }
    }

	override void OnExecuteServer(ActionData action_data) 
	{
        UndergroundHatch undergroundbase = UndergroundHatch.Cast(action_data.m_Target.GetObject());
        PlayerIdentity playerId = action_data.m_Player.GetIdentity();

        if (undergroundbase) 
		{
            GetCodeLockLogger().WriteLog("attach", playerId, undergroundbase.GetPosition());
        }
    }
}
#endif