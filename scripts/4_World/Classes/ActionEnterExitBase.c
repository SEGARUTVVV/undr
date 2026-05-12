
//not used => has been replaced with ActionInterfactLockOnUndergroundHatch
class ActionEnterLockedBase: ActionOpenFence {
	override string GetText() {
		return "Enter Locked Base";
	}

	override bool ActionCondition( PlayerBase player, ActionTarget target, ItemBase item ) {
		UndergroundHatch hatch;
		/*if ( (Class.CastTo(hatch, target.GetObject()) || Class.CastTo(hatch, target.GetParent())) && hatch.IsPadlocked() && hatch.IsConnected()) {
			return true;
		}
		return false;*/
		return true;
	}

	override void OnStartServer( ActionData action_data ) {
		UndergroundHatch hatch;
		PlayerBase player = PlayerBase.Cast(action_data.m_Player);
		/*if ((Class.CastTo(hatch, action_data.m_Target.GetObject()) || Class.CastTo(hatch, action_data.m_Target.GetParent()))  && hatch.IsPadlocked()&& hatch.IsConnected() && player && player.GetIdentity()){
			if ( hatch.CanUnlockPadlock(player.GetIdentity())){
				hatch.TeleportToBase(player);
			} else {
				hatch.GetPadlock().RPCSingleParam(PADLOCK_OPENREQUEST, new Param1<bool>(true), true, player.GetIdentity());
			}
		}*/
			hatch.TeleportToBase(player);
	}
}

//not used => has been replaced with ActionInterfactLockOnUndergroundHatch
class ActionEnterBase extends ActionInteractBase {

	void ActionEnterBase() {
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONMOD_INTERACTONCE;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_ERECT;
	}


	override void CreateConditionComponents() {
		m_ConditionTarget = new  CCTObject(UAMaxDistances.DEFAULT);;
		m_ConditionItem = new CCINone;
	}

	override string GetText() {
		return "Enter Base";
	}


	override bool ActionCondition( PlayerBase player, ActionTarget target, ItemBase item ){
		UndergroundHatch hatch;
		PlayerBase thePlayer = PlayerBase.Cast(player);
		if ((Class.CastTo(hatch, target.GetObject()) || Class.CastTo(hatch, target.GetParent())) && thePlayer){
			#ifdef CodeLock
				return hatch.IsConnected() && !hatch.GetCodeLock();
			#else
				return hatch.IsConnected();
			#endif
		}
		return false;
	}


	override void OnStart(ActionData action_data) {
		super.OnStart(action_data);
		action_data.m_Player.GetCommand_Move().ForceStance(DayZPlayerConstants.STANCEMASK_ERECT);
	}

	override void OnStartClient( ActionData action_data ) {
		super.OnStartClient(action_data);
		if (action_data && action_data.m_Target)
		{
			UndergroundHatch hatch;
			if ((Class.CastTo(hatch, action_data.m_Target.GetObject()) || Class.CastTo(hatch, action_data.m_Target.GetParent()))){
				string cname;
				vector pos,ori;
				if ( hatch.GetBaseTempData(cname,pos,ori) ){
					vector tempPos = pos - Vector(0,0.01,0);
					EntityAI tempbase = EntityAI.Cast(GetGame().CreateObject(cname,tempPos,true));
					tempbase.SetOrientation(ori);
				}
			}
		}
	}

	override void OnExecuteServer( ActionData action_data ) {
		super.OnExecuteServer(action_data);
		if (action_data && action_data.m_Target && action_data.m_Player){
			UndergroundHatch hatch;
			PlayerBase thePlayer = PlayerBase.Cast(action_data.m_Player);
			if ((Class.CastTo(hatch, action_data.m_Target.GetObject()) || Class.CastTo(hatch, action_data.m_Target.GetParent())) && thePlayer){
				if (hatch.IsConnected()){
					hatch.TeleportToBase(thePlayer);
				}
			}
		}
	}
};

class ActionExitBase extends ActionInteractBase
{

	void ActionExitBase() {
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONMOD_INTERACTONCE;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_ERECT;
	}

	override void CreateConditionComponents() {
		// m_ConditionTarget = new CCTObject(UAMaxDistances.DEFAULT);;
		m_ConditionTarget = new CCTObject(20);
		m_ConditionItem = new CCINone;
	}

	override string GetText() {
		return "Exit Base";
	}

	override bool HasProneException() {
		return true;
	}

	override bool ActionCondition( PlayerBase player, ActionTarget target, ItemBase item ) {
		UndergroundBase base;
		PlayerBase thePlayer = PlayerBase.Cast(player);
		if ((Class.CastTo(base, target.GetObject()) || Class.CastTo(base, target.GetParent()))  && thePlayer){
			string compName = base.GetActionComponentName( target.GetComponentIndex() );
			compName.ToLower();
			return (compName == "ladder");
		}
		return false;
	}


	override void OnExecuteServer( ActionData action_data ) {
		if (action_data && action_data.m_Target && action_data.m_Player){
			UndergroundBase base;
			PlayerBase thePlayer = PlayerBase.Cast(action_data.m_Player);
			if ((Class.CastTo(base, action_data.m_Target.GetObject()) || Class.CastTo(base, action_data.m_Target.GetParent())) && thePlayer){
				base.TeleportToHatch(thePlayer);
			}
		}
	}
};
