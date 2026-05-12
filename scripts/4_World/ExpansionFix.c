#ifdef EXPANSIONMODBASEBUILDING
modded class ActionBuildPart
{
    override bool ActionCondition( PlayerBase player, ActionTarget target, ItemBase item )
    {
        if ( !super.ActionCondition( player, target, item ) )
            return false;

        if ( player.IsInTerritory() )
        {
            //! If it was deployable, it's also buildable
            ItemBase targetItem = ItemBase.Cast( target.GetObject() );
            if (ActionDeployObject.CanDeployInTerritory(player, targetItem))
                return true;

            if (GetGame().IsServer() && player.GetIdentity())
                ExpansionNotification("STR_EXPANSION_TERRITORY_TITLE", "STR_EXPANSION_TERRITORY_ENEMY_TERRITORY").Error(player.GetIdentity());

            return false;
        }
        return true;
    }
};
#endif