class ActionUpgradeUndergroundBaseStage1CB : ActionContinuousBaseCB
{
	override void CreateActionComponent()
	{
		m_ActionData.m_ActionComponent = new CAContinuousTime(GetUndergroundBaseConfig().UpgradeDigTime);
	}
};

class ActionUpgradeUndergroundBaseStage1 extends ActionContinuousBase {

	
	void ActionUpgradeUndergroundBaseStage1()
	{
		m_CallbackClass		= ActionUpgradeUndergroundBaseStage1CB;
		m_FullBody			= true;
		m_CommandUID        = DayZPlayerConstants.CMD_ACTIONFB_DIGMANIPULATE;
		m_StanceMask        = DayZPlayerConstants.STANCEMASK_ERECT;
		m_SpecialtyWeight 	= UASoftSkillsWeight.ROUGH_LOW;
	}
	
	override void CreateConditionComponents()  
	{
		m_ConditionItem = new CCINonRuined;
		m_ConditionTarget = new CCTNone;
	}
	
	override string GetText()
	{
		return "Upgrade Base";
	}
	
	
	override bool ActionCondition( PlayerBase player, ActionTarget target, ItemBase item )
	{
		UndergroundBaseLv1 targetItem;
		if ( Class.CastTo(targetItem, target.GetObject()) || Class.CastTo(targetItem, target.GetParent())) {
			#ifdef HEROESANDBANDITSMOD_V2
			if (Math.AbsInt(player.HABLevel()) < 4)
				return false;
			#endif
			return !targetItem.IsDugOut();
		}
		return false;
	}
	
	
	
	override void OnFinishProgressServer( ActionData action_data )
	{
		UndergroundBaseLv1 targetItem;
		if ( Class.CastTo(targetItem, action_data.m_Target.GetObject()) || Class.CastTo(targetItem, action_data.m_Target.GetParent())) {
			targetItem.SetDugOut();
			action_data.m_MainItem.DecreaseHealth( UADamageApplied.BUILD, false );
			action_data.m_Player.GetSoftSkillsManager().AddSpecialty( m_SpecialtyWeight );
		}
	}
}

class ActionUpgradeUndergroundBaseStage2CB : ActionContinuousBaseCB
{
	override void CreateActionComponent()
	{
		m_ActionData.m_ActionComponent = new CAContinuousTime(GetUndergroundBaseConfig().UpgradeBuilTime);
	}
};

class ActionUpgradeUndergroundBaseStage2 extends ActionContinuousBase {

	void ActionUpgradeUndergroundBaseStage2()  
	{
		m_CallbackClass = ActionUpgradeUndergroundBaseStage2CB;
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_ASSEMBLE;
		m_FullBody = true;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT;
		m_SpecialtyWeight = UASoftSkillsWeight.ROUGH_HIGH;
	}
	
	override void CreateConditionComponents()  
	{
		m_ConditionItem = new CCINonRuined;
		m_ConditionTarget = new CCTNone;
	}
	
	override string GetText()
	{
		return "Complete Upgrade";
	}
	
	override bool ActionCondition( PlayerBase player, ActionTarget target, ItemBase item )
	{
		UndergroundBaseLv1 targetItem;
		if ( Class.CastTo(targetItem, target.GetObject()) || Class.CastTo(targetItem, target.GetParent())) {
			#ifdef HEROESANDBANDITSMOD_V2
			if (Math.AbsInt(player.HABLevel()) < 4)
				return false
			#endif

		#ifdef JM_CommunityOnlineTools
			#ifdef SERVER
				PlayerIdentity identity = player.GetIdentity();
				if (GetCommunityOnlineToolsBase().IsActive(identity) && GetPermissionsManager().HasPermission("Actions.QuickActions", identity))
				{
					return true;
				}
			#else
				if (GetCommunityOnlineToolsBase().IsActive() && GetPermissionsManager().HasPermission("Actions.QuickActions"))
				{
					return true;
				}
			#endif
		#endif

			return targetItem.CanUpgradeBase();
		}
		return false;
	}
	

	override void OnFinishProgressServer( ActionData action_data )
	{
		UndergroundBaseLv1 targetItem;
		if ( Class.CastTo(targetItem, action_data.m_Target.GetObject()) || Class.CastTo(targetItem, action_data.m_Target.GetParent())) {
			if (targetItem.CanUpgradeBase()){
				targetItem.UpgradeTo("UndergroundBaseLv2");
				// action_data.m_MainItem.DecreaseHealth( UADamageApplied.BUILD, false );
				action_data.m_Player.GetSoftSkillsManager().AddSpecialty( m_SpecialtyWeight );
				action_data.m_MainItem.DecreaseHealth( getBaseBuildToolDamage(), false );
			}
		}
	}
	
	override void OnFinishProgressClient( ActionData action_data )
	{
		UndergroundBaseLv1 targetItem;
		if ( Class.CastTo(targetItem, action_data.m_Target.GetObject()) || Class.CastTo(targetItem, action_data.m_Target.GetParent())) {
			vector tempPos = targetItem.GetPosition() - Vector(0,0.01,0);
			EntityAI tempbase = EntityAI.Cast(GetGame().CreateObject("UndergroundBaseLv2Temp",tempPos,true));
			tempbase.SetOrientation(targetItem.GetOrientation());
		}
	}

 	int getBaseBuildToolDamage()
    {
        if (GetUndergroundBaseConfig())
        {
            return GetUndergroundBaseConfig().BaseBuildToolDamage;
        }
        else
        {
            return 1;
        }
    }
}


class ActionUpgradeUndergroundBaseStage1_2 extends ActionContinuousBase {

	
	void ActionUpgradeUndergroundBaseStage1_2()
	{
		m_CallbackClass		= ActionUpgradeUndergroundBaseStage1CB;
		m_FullBody			= true;
		m_CommandUID        = DayZPlayerConstants.CMD_ACTIONFB_DIGMANIPULATE;
		m_StanceMask        = DayZPlayerConstants.STANCEMASK_ERECT;
		m_SpecialtyWeight 	= UASoftSkillsWeight.ROUGH_LOW;
	}
	
	override void CreateConditionComponents()  
	{
		m_ConditionItem = new CCINonRuined;
		m_ConditionTarget = new CCTNone;
	}
	
	override string GetText()
	{
		return "Upgrade Base";
	}
	
	
	override bool ActionCondition( PlayerBase player, ActionTarget target, ItemBase item )
	{
		UndergroundBaseLv2 targetItem;
		if ( Class.CastTo(targetItem, target.GetObject()) || Class.CastTo(targetItem, target.GetParent())) {
			#ifdef HEROESANDBANDITSMOD_V2
			if (Math.AbsInt(player.HABLevel()) < 4)
				return false
			#endif
			return !targetItem.IsDugOut();
		}
		return false;
	}
	
	
	
	override void OnFinishProgressServer( ActionData action_data )
	{
		UndergroundBaseLv2 targetItem;
		if ( Class.CastTo(targetItem, action_data.m_Target.GetObject()) || Class.CastTo(targetItem, action_data.m_Target.GetParent())) {
			targetItem.SetDugOut();
			// action_data.m_MainItem.DecreaseHealth( UADamageApplied.BUILD, false );
			action_data.m_MainItem.DecreaseHealth( getBaseBuildToolDamage(), false );
			action_data.m_Player.GetSoftSkillsManager().AddSpecialty( m_SpecialtyWeight );
		}
	}

 	int getBaseBuildToolDamage()
    {
        if (GetUndergroundBaseConfig())
        {
            return GetUndergroundBaseConfig().BaseBuildToolDamage;
        }
        else
        {
            return 1;
        }
    }
}



class ActionUpgradeUndergroundBaseStage1_3 extends ActionContinuousBase {

	void ActionUpgradeUndergroundBaseStage1_3()  
	{
		m_CallbackClass = ActionUpgradeUndergroundBaseStage2CB;
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_ASSEMBLE;
		m_FullBody = true;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT;
		m_SpecialtyWeight = UASoftSkillsWeight.ROUGH_HIGH;
	}
	
	override void CreateConditionComponents()  
	{
		m_ConditionItem = new CCINonRuined;
		m_ConditionTarget = new CCTNone;
	}
	
	override string GetText()
	{
		return "Complete Upgrade";
	}
	
	override bool ActionCondition( PlayerBase player, ActionTarget target, ItemBase item )
	{
		UndergroundBaseLv2 targetItem;
		if ( Class.CastTo(targetItem, target.GetObject()) || Class.CastTo(targetItem, target.GetParent())) {
			#ifdef HEROESANDBANDITSMOD_V2
			if (Math.AbsInt(player.HABLevel()) < 4)
				return false
			#endif

		#ifdef JM_CommunityOnlineTools
			#ifdef SERVER
				PlayerIdentity identity = player.GetIdentity();
				if (GetCommunityOnlineToolsBase().IsActive(identity) && GetPermissionsManager().HasPermission("Actions.QuickActions", identity))
				{
					return true;
				}
			#else
				if (GetCommunityOnlineToolsBase().IsActive() && GetPermissionsManager().HasPermission("Actions.QuickActions"))
				{
					return true;
				}
			#endif
		#endif

			return targetItem.CanUpgradeBase();
		}
		return false;
	}
	
	override void OnFinishProgressServer( ActionData action_data )
	{
		UndergroundBaseLv2 targetItem;
		if ( Class.CastTo(targetItem, action_data.m_Target.GetObject()) || Class.CastTo(targetItem, action_data.m_Target.GetParent())) {
			if (targetItem.CanUpgradeBase()){
				targetItem.UpgradeTo("UndergroundBaseLv3");
				// action_data.m_MainItem.DecreaseHealth( UADamageApplied.BUILD, false );
				action_data.m_MainItem.DecreaseHealth( getBaseBuildToolDamage(), false );
				action_data.m_Player.GetSoftSkillsManager().AddSpecialty( m_SpecialtyWeight );
			}
		}
	}

	
	override void OnFinishProgressClient( ActionData action_data )
	{
		UndergroundBaseLv2 targetItem;
		if ( Class.CastTo(targetItem, action_data.m_Target.GetObject()) || Class.CastTo(targetItem, action_data.m_Target.GetParent())) {
			vector tempPos = targetItem.GetPosition() - Vector(0,0.01,0);
			EntityAI tempbase = EntityAI.Cast(GetGame().CreateObject("UndergroundBaseLv3Temp",tempPos,true));
			tempbase.SetOrientation(targetItem.GetOrientation());
		}
	}

 	int getBaseBuildToolDamage()
    {
        if (GetUndergroundBaseConfig())
        {
            return GetUndergroundBaseConfig().BaseBuildToolDamage;
        }
        else
        {
            return 1;
        }
    }
}