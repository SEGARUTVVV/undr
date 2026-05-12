class ActionDigUndergroundBaseCB : ActionContinuousBaseCB
{
	override void CreateActionComponent()
	{
		m_ActionData.m_ActionComponent = new CAContinuousTime(GetUndergroundBaseConfig().HatchDigTime);
	}
};


class ActionDigUndergroundBase: ActionContinuousBase
{

	void ActionDigUndergroundBase()
	{
		m_CallbackClass		= ActionDigUndergroundBaseCB;
		m_FullBody			= true;
		m_CommandUID        = DayZPlayerConstants.CMD_ACTIONFB_DIGMANIPULATE;
		m_StanceMask        = DayZPlayerConstants.STANCEMASK_ERECT;
		m_SpecialtyWeight 	= UASoftSkillsWeight.ROUGH_LOW;
	}

	override string GetText()
	{
		return "Dig Base";
	}

	override void CreateConditionComponents()
	{
		m_ConditionItem = new CCINonRuined;
		m_ConditionTarget = new CCTSurface(3.5);
	}

	override bool ActionCondition( PlayerBase player, ActionTarget target, ItemBase item )
	{

		if ( player.IsPlacingLocal() )
			return false;

		if (CanBePlaced(player, target.GetCursorHitPos()))
		{
			return true;
		}

		return false;
	}

	


	bool CanBePlaced( Man player, vector position )
	{
		vector playerPos = player.GetPosition();

		if (playerPos[1] > UNDERGOUNDBASE_OFFESETHEIGHT_MIN ){ //Temp fix till can think of something better
			return false;
		}

		ref array<Object> nearest_objects = new array<Object>;
		ref array<CargoBase> proxy_cargos = new array<CargoBase>;
		vector pos = position;
		pos[1] = pos[1] - 1;
		GetGame().GetObjectsAtPosition3D( pos, UNDERGOUNDBASE_MINDISTANCEBETWEEN, nearest_objects, proxy_cargos );

		for ( int i = 0; i < nearest_objects.Count(); ++i ) {
			Object object = nearest_objects.Get( i );
			if ( object.IsInherited( UndergroundHatch ) || vector.Distance(object.GetPosition(), position) < 1.4 ) {
				return false;
			}
		}
		string surface_type;
		GetGame().SurfaceGetType3D( position[0], position[1], position[2], surface_type );

		return GetGame().IsSurfaceDigable(surface_type);
	}

	override void OnFinishProgressServer( ActionData action_data )
	{
		super.OnFinishProgressServer(action_data);
		UndergroundHatch hatch = UndergroundHatch.Cast( GetGame().CreateObjectEx("UndergroundHatch", action_data.m_Target.GetCursorHitPos(), ECE_PLACE_ON_SURFACE));
		vector newPos = hatch.GetPosition() + "0 -0.45 0";
		if (hatch){
			hatch.SetPosition( newPos );
			hatch.SetOrientation(action_data.m_Player.GetOrientation());
			action_data.m_MainItem.DecreaseHealth( UADamageApplied.BUILD, false );
			action_data.m_Player.GetSoftSkillsManager().AddSpecialty( m_SpecialtyWeight );
		}else {
			super.OnFinishProgressServer(action_data);
			//Should damage tool!
			action_data.m_MainItem.DecreaseHealth( getBaseBuildToolDamageUB(), false );
		}
	}
    
    int getBaseBuildToolDamageUB()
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