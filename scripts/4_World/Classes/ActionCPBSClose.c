class ActionCPBSClose: ActionInteractBase
{
	void ActionCPBSClose()
	{
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONMOD_OPENDOORFW;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_CROUCH | DayZPlayerConstants.STANCEMASK_ERECT;
		m_HUDCursorIcon = CursorIcons.CloseDoors;
	}

	override void CreateConditionComponents()  
	{
		m_ConditionItem = new CCINone;
		m_ConditionTarget = new CCTNone;
	}

	override string GetText()
	{
		return "#close";
	}

	override bool ActionCondition( PlayerBase player, ActionTarget target, ItemBase item )
	{
		if( !target ) return false;

		if(!IsInReach(player, target, UAMaxDistances.DEFAULT)) return false;

		UndergroundBase building = UndergroundBase.Cast(target.GetObject());

		if(!building) return false;

		string selection = target.GetObject().GetActionComponentName(target.GetComponentIndex());
		if(selection && (selection == "doors1" || selection == "Component11"))
			return building.IsOpen();
			
		return false;
	}

	override void OnStartServer( ActionData action_data )
	{
		UndergroundBase building = UndergroundBase.Cast(action_data.m_Target.GetObject());
		if(building)		
		{	
			building.Close();
			return;
		}
	}
};