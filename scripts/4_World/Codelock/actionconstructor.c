#ifdef CodeLock
modded class ActionConstructor {
    override void RegisterActions(TTypenameArray actions) {
        super.RegisterActions(actions);

        actions.Insert(ActionDestroyCodeLockOnUB);
        actions.Insert(ActionInteractLockOnUB);
        actions.Insert(ActionAttachCodeLockToUB);
        actions.Insert(ActionManageLockOnUB);
        actions.Insert(ActionLockAdminOnUB);
    }
}
#endif