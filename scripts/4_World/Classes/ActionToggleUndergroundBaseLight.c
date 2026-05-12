class ActionToggleUndergroundBaseLight : ActionInteractBase
{
	void ActionToggleUndergroundBaseLight()
	{
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONMOD_INTERACTONCE;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_CROUCH | DayZPlayerConstants.STANCEMASK_ERECT;
		m_Text = "#turn_on";
	}

	override void CreateConditionComponents()
	{
		m_ConditionItem = new CCINone();
		m_ConditionTarget = new CCTObject(UAMaxDistances.BASEBUILDING);
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		UndergroundBaseLv3 undergroundBase;
		if (!Class.CastTo(undergroundBase, target.GetObject()))
		{
			return false;
		}

		if (undergroundBase.IsUndergroundLightOn())
		{
			m_Text = "#turn_off";
		}
		else
		{
			m_Text = "#turn_on";
		}

		// allow the action if the current component index is the named selection button
		return undergroundBase.GetActionComponentName(target.GetComponentIndex()) == "switch";
	}

	override void OnExecuteServer(ActionData action_data)
	{
		UndergroundBaseLv3 undergroundBase;
		if (Class.CastTo(undergroundBase, action_data.m_Target.GetObject()))
		{
			undergroundBase.ToggleUndergroundLighting();
		}
	}
}
