#ifdef BASICTERRITORIES
modded class ActionBuildPart: ActionContinuousBase
{
    override bool ActionCondition( PlayerBase player, ActionTarget target, ItemBase item )
    {    
        UndergroundHatch hatch;
        if (target.GetObject() && target.GetObject().CanUseConstructionBuild() && (Class.CastTo(hatch, target.GetObject()) || Class.CastTo(hatch, target.GetParent())))
            return UndergroundBasesActionCondition(player, target, item);

        return super.ActionCondition(player, target, item);
    }

    bool UndergroundBasesActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
    {
        if (player.IsPlacingLocal() || player.IsPlacingServer())
            return false;
        
        if (player.GetBrokenLegs() == eBrokenLegs.BROKEN_LEGS)
            return false;
        
        if (target.GetObject() && (!target.GetObject().CanUseConstructionBuild() || target.GetObject().CanUseHandConstruction()))
            return false;
        
        if ((!GetGame().IsDedicatedServer()))
        {
            if (MiscGameplayFunctions.ComplexBuildCollideCheckClient(player, target, item, m_VariantID))
                return true;

            return false;
        }
        
        return true;
    }
}
#endif