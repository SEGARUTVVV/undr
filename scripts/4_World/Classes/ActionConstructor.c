modded class ActionConstructor  {
    override void RegisterActions(TTypenameArray actions) {
        super.RegisterActions(actions);
        actions.Insert(ActionEnterBase);
        actions.Insert(ActionExitBase);
        actions.Insert(ActionDigUndergroundBase);
        actions.Insert(ActionUpgradeUndergroundBaseStage1);
        actions.Insert(ActionUpgradeUndergroundBaseStage2);
        actions.Insert(ActionUpgradeUndergroundBaseStage1_2);
        actions.Insert(ActionUpgradeUndergroundBaseStage1_3);
        actions.Insert(ActionCPBSClose);
        actions.Insert(ActionCPBSOpen);
		actions.Insert(ActionToggleUndergroundBaseLight);

        #ifdef CodeLock
          actions.Insert(ActionInteractLockOnUndergroundHatch);
          actions.Insert(ActionManageLockOnUndergroundHatch);
          actions.Insert(ActionLockAdminOnUndergroundHatch);
          actions.Insert(ActionDestroyCodeLockOnUndergroundHatch);
        #endif
    }
}

modded class Shovel extends ItemBase {

	override void SetActions() {
		super.SetActions();
		AddAction(ActionDigUndergroundBase);
		AddAction(ActionUpgradeUndergroundBaseStage1);
		AddAction(ActionUpgradeUndergroundBaseStage1_2);
	}
}

modded class FieldShovel extends ItemBase {

	override void SetActions() {
		super.SetActions();
		AddAction(ActionDigUndergroundBase);
		AddAction(ActionUpgradeUndergroundBaseStage1);
		AddAction(ActionUpgradeUndergroundBaseStage1_2);
	}

}

modded class Hammer {

	override void SetActions() {
		super.SetActions();
		AddAction(ActionUpgradeUndergroundBaseStage2);
		AddAction(ActionUpgradeUndergroundBaseStage1_3);
	}

}

modded class Hatchet {

	override void SetActions() {
		super.SetActions();
		AddAction(ActionUpgradeUndergroundBaseStage2);
		AddAction(ActionUpgradeUndergroundBaseStage1_3);
	}
}

modded class ActionDigWorms: ActionContinuousBase
{

	override bool ActionCondition( PlayerBase player, ActionTarget target, ItemBase item )
	{
		if (item && item.IsInherited(Shovel)){
			return false;
		}
		return super.ActionCondition(player,target,item);
	}
}
