class UndergroundHatch3 extends UndergroundHatch {

	string BaseClassName(){
		return "UndergroundBase3";
	}
}
class UndergroundHatch2 extends UndergroundHatch {

	string BaseClassName(){
		return "UndergroundBase2";
	}
}
class UndergroundHatch extends BaseBuildingBase {
	
	UndergroundBaseConfig  GetUnderGroundBaseConfig;
	
	protected UndergroundBase m_base;
	protected int m_Base_b1 = 0;
	protected int m_Base_b2 = 0;
	protected int m_Base_b3 = 0;
	protected int m_Base_b4 = 0;
	protected bool m_IsConnected = false;
	protected bool m_IsBuilt = false;
	protected string m_TempBaseType = "";
	protected vector m_Base_Pos = vector.Zero;
	protected vector m_Base_Ori = vector.Zero;
	protected string m_Owner_GUID = "";



	override void EEItemAttached(EntityAI item, string slot_name)
    {
        super.EEItemAttached(item, slot_name);
  		if ( GetGame().IsServer() )
        {	
			string attType = item.GetType();
			if (slot_name == "CamoNet")
			{				
				if(attType == "CamoNet")
				SetAnimationPhase ("CamoNet_Cover", 0);
				
			}
		}
	}
	
 	override void EEItemDetached(EntityAI item, string slot_name)
    {
		super.EEItemDetached(item, slot_name);
        if (GetGame().IsServer() )
        {	
			if (slot_name == "CamoNet")
			{
				SetAnimationPhase ("CamoNet_Cover", 1);
			}
		}
	}

	void UndergroundHatch(){
		RegisterNetSyncVariableBool("m_IsBuilt");
		RegisterNetSyncVariableBool("m_IsConnected");
		if (GetGame().IsDedicatedServer()){
			SetAllowDamage(false);
		} else {
			GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(this.RequestMetaData,3000);
		}
	}

	void RequestMetaData(){
		Print("Requesting Hatch Meta Data");
		RPCSingleParam(6767948,new Param1<bool>(true),true);
	}

	bool IsConnected(){
		return m_IsConnected;
	}

	#ifdef CodeLock
		bool IsPadlocked(){
			return IsCodeLocked();
		}
	#endif

	UndergroundBase GetUndergroundBase(){
		return m_base;
	}

	bool GetBaseTempData(out string cName, out vector pos, out vector ori){
		if (m_TempBaseType == ""){
			return false;
		}
		cName = m_TempBaseType;
		pos = m_Base_Pos;
		ori = m_Base_Ori;
		return true;
	}

	string BaseClassName(){
		return "UndergroundBaseLv1";
	}


	void CreateBase(){
		vector pos = GetPosition();
		int rnd = Math.RandomInt(UNDERGOUNDBASE_OFFESETHEIGHT_MIN + 1,UNDERGOUNDBASE_OFFESETHEIGHT_MAX);

		vector offset =  Vector(0, rnd,0);
		vector newPos = pos + offset;

		EntityAI entity = EntityAI.Cast(GetGame().CreateObject(BaseClassName(), newPos));
		vector ori = GetOrientation();
		entity.SetOrientation(Vector(ori[0],0,0));
		SetNewBase(UndergroundBase.Cast(entity));
	}

	override void OnPlacementComplete( Man player, vector position = "0 0 0", vector orientation = "0 0 0" )
	{
		super.OnPlacementComplete( player, position, orientation );
		if (GetGame().IsClient()){return;}
	}

	override void EEDelete(EntityAI parent){
		if (m_base && GetGame() && GetGame().IsServer()){
			GetGame().ObjectDelete(m_base);
		}
		super.EEDelete(parent);
	}

	bool TeleportToBase(DayZPlayer player){
		if (!m_base){
			#ifdef UNIVERSALAPI
			UUtil.SendNotification("Error"," Can't find base please contact an admin", player.GetIdentity());
			#endif
			return false;
		}
		vector pos = m_base.GetSpawnPos();
		Print(pos);
		player.SetPosition(pos);
		GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(PlayerBase.Cast(player).StandBackUp,400);
		//thread CheckPlayerPosition(player, m_base.GetSpawnPos());
		return true;
	}

	void CheckPlayerPosition(DayZPlayer player, vector targetPosition, int attempt = 3)
	{
		vector startPos = player.GetPosition();

		for (int i = 0; i < 60; i++) 
		{
			vector currentPos = player.GetPosition();
			if (Math.AbsFloat(startPos[1] - currentPos[1]) > 1.5) 
			{ // if the height changed by more than 1.5 meter
				player.SetPosition(targetPosition);
				GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(PlayerBase.Cast(player).StandBackUp, 400);
				if(attempt > 0)
				{
					attempt--;
					thread CheckPlayerPosition(player, targetPosition, attempt);
				}
				return;
			}
			Sleep(1000); // wait for 1 second
    	}
	}

	vector GetSpawnPos(){
		if (MemoryPointExists("spawnpoint")){
			return ModelToWorld(GetMemoryPointPos("spawnpoint"));
		}
		return vector.Zero;
	}

	override bool OnStoreLoad(ParamsReadContext ctx, int version)
	{
		if ( !super.OnStoreLoad( ctx, version ) ) {
			return false;
		}
		if (!ctx.Read( m_Base_b1 )) {
			return false;
		}
		if (!ctx.Read( m_Base_b2 )) {
			return false;
		}
		if (!ctx.Read( m_Base_b3 )) {
			return false;
		}
		if (!ctx.Read( m_Base_b4 )) {
			return false;
		}
		if (!ctx.Read( m_Owner_GUID )) {
			return false;
		}
		return true;
	}

	override void OnStoreSave(ParamsWriteContext ctx)
	{
		super.OnStoreSave(ctx);
		ctx.Write( m_Base_b1 );
		ctx.Write( m_Base_b2 );
		ctx.Write( m_Base_b3 );
		ctx.Write( m_Base_b4 );
		ctx.Write( m_Owner_GUID );
	}

	override void OnRPC(PlayerIdentity sender, int rpc_type, ParamsReadContext ctx)
	{
		super.OnRPC(sender, rpc_type, ctx);

		if (rpc_type == 6767948 && GetGame().IsClient()) {
			Param3<string,vector,vector> data;
			if (ctx.Read(data)){
				m_TempBaseType = data.param1;
				m_Base_Pos = data.param2;
				m_Base_Ori = data.param3;
				Print("Received Hatch Meta Data " + m_TempBaseType);
			}
		}
		if (rpc_type == 6767948 && GetGame().IsDedicatedServer() && sender && GetUndergroundBase()) {
			Print("Sending Hatch Meta Data");
			RPCSingleParam(6767948, new Param3<string,vector,vector>(GetUndergroundBase().GetLocalTempClassName(),GetUndergroundBase().GetPosition(),GetUndergroundBase().GetOrientation()),true,sender);
		}
	}

	void SetNewBase(UndergroundBase base){
		int b1,b2,b3,b4;
		int c1,c2,c3,c4;
		GetPersistentID(b1,b2,b3,b4);
		base.SetHatchIds(b1,b2,b3,b4);
		base.GetPersistentID(c1,c2,c3,c4);
		SetBaseIds(c1,c2,c3,c4);
		SetBase(base);
		base.SetHatch(UndergroundHatch.Cast(this));
	}
	void SetBase(UndergroundBase base) {
		Class.CastTo(m_base, base);
		m_IsConnected = true;
		SetSynchDirty();
		float lifetime = GetLifetime();
		m_base.SetLifetime(lifetime);
	}

	void SetBaseIds(int b1, int b2, int b3, int b4) {
		m_Base_b1 = b1;
		m_Base_b2 = b2;
		m_Base_b3 = b3;
		m_Base_b4 = b4;
	}

	override void AfterStoreLoad() {
		super.AfterStoreLoad();

		UpdateVisuals();

		if (m_Base_b1 != 0 && m_Base_b2 != 0 && m_Base_b3 != 0 && m_Base_b4 != 0){
			m_base = UndergroundBase.Cast(GetGame().GetEntityByPersitentID(m_Base_b1,m_Base_b2,m_Base_b3,m_Base_b4));
			if (!m_base){
				//Error2("UnderGround Bases", "Hatch could not locate base");
			} else {
				m_base.SetHatch(UndergroundHatch.Cast(this));
				m_IsConnected = true;
				SetSynchDirty();
			}
		} else {
			//Error2("UnderGround Bases", "Hatch doesn't have base persitance Ids set");
		}
	}

	override bool CanDisplayCargo() {
		return false;
	}
	override bool CanPutInCargo( EntityAI parent ) {
		return false;
	}
	override bool CanPutAsAttachment( EntityAI parent ) {
		return false;
	}
	override bool CanPutIntoHands( EntityAI parent ) {
		return false;
	}
	override bool IsTakeable(){
		return false;
	}

	override bool IsDeployable(){
		return true;
	}

	override void SetActions() {
		super.SetActions();
		//AddAction(ActionSetPadlockPin);
		//AddAction(ActionOpenLockInterface);
		AddAction(ActionTogglePlaceObject);
		AddAction(ActionDeployObject);
		AddAction(ActionEnterBase);
		#ifdef CodeLock
			AddAction(ActionEnterLockedBase);
			AddAction(ActionInteractLockOnUndergroundHatch);
			AddAction(ActionManageLockOnUndergroundHatch);
	    AddAction(ActionLockAdminOnUndergroundHatch);
		#endif
	}


	override bool IsOpen(){
		return !IsConnected();
	}


	/*
	--------------------------------------------------------------------------------------------


	BASEBUILDING

	--------------------------------------------------------------------------------------------
	*/
	const float MAX_FLOOR_VERTICAL_DISTANCE 		= 0.5;
	const float MIN_ACTION_DETECTION_ANGLE_RAD 		= 0.35;		//0.35 RAD = 20 DEG
	const float MAX_ACTION_DETECTION_DISTANCE 		= 2.0;		//meters
	const float MAX_ACTION_DETECTION_ANGLE_RAD 		= 1.3;		//1.3 RAD = ~75 DEG
	bool IsBuilt(){
		Construction construction = GetConstruction();
		map<string, ref ConstructionPart> parts = construction.GetConstructionParts();
		bool isBuilt = true;
		for (int i = 0; i < parts.Count(); i++){
			isBuilt = (isBuilt && construction.IsPartConstructed(parts.GetKey(i)));
		}

		return isBuilt;
	}

	override bool CanDisplayAttachmentCategory(string category_name) {
		if ( category_name == "Locks" && HasBase() )
			return true;
		else if ( category_name == "Dirt" && !HasBase() )
			return true;
		else if ( category_name == "Attachments" && HasBase() )
			return true;
		else
			return false;

    }


	ItemBase FoldBaseBuildingObject()
	{
		ItemBase item = CreateConstructionKit();
		DestroyConstruction();
		return item;
	}



	override int GetMeleeTargetType()
	{
		return EMeleeTargetType.NONALIGNABLE;
	}

	//--- CONSTRUCTION KIT
	ItemBase CreateConstructionKit()
	{
		ItemBase construction_kit = ItemBase.Cast( GetGame().CreateObject( GetConstructionKitType(), GetKitSpawnPosition() ) );
		if ( m_ConstructionKitHealth > 0 )
		{
			construction_kit.SetHealth( m_ConstructionKitHealth );
		}

		return construction_kit;
	}

	override vector GetKitSpawnPosition()
	{
		if ( MemoryPointExists( "kit_spawn_position" ) )
		{
			vector position;
			position = GetMemoryPointPos( "kit_spawn_position" );

			return ModelToWorld( position );
		}

		return GetPosition();
	}

	override string GetConstructionKitType()
	{
		return "";
	}

	override bool CanDisplayAttachmentSlot( string slot_name )
	{
		return true;
	}

	//returns true if attachment slot position is within given range
	override bool CheckSlotVerticalDistance( int slot_id, PlayerBase player )
	{
		return true;
	}
	//--- ATTACHMENT & CONDITIONS
	override bool CanReceiveAttachment( EntityAI attachment, int slotId )
	{
		//manage action initiator (AT_ATTACH_TO_CONSTRUCTION)
		if ( !GetGame().IsMultiplayer() || GetGame().IsClient() )
		{
			PlayerBase player = PlayerBase.Cast( GetGame().GetPlayer() );
			if ( player )
			{
				ConstructionActionData construction_action_data = player.GetConstructionActionData();

				//reset action initiator
				construction_action_data.SetActionInitiator( NULL );
			}
		}
		return true;
	}

	override bool CanBeRepairedToPristine()
	{
		return true;
	}
		//returns true if player->mem_point position is within given range
	override bool CheckMemoryPointVerticalDistance( float max_dist, string selection, PlayerBase player )
	{
		if ( player )
		{
			//check vertical distance
			vector player_pos = player.GetPosition();
			vector pos;

			if ( MemoryPointExists( selection ) )
			{
				pos = ModelToWorld( GetMemoryPointPos( selection ) );
			}

			if ( Math.AbsFloat( player_pos[1] - pos[1] ) <= max_dist )
			{
				return true;
			}
			else
			{
				return false;
			}
		}

		return true;
	}
	// ---

	override void OnPartBuiltServer( notnull Man player, string part_name, int action_id )
	{
		super.OnPartBuiltServer( player, part_name, action_id );
		if (IsBuilt()){
			m_IsBuilt = true;
			CreateBase();
		} else {
			m_IsBuilt = false;
		}
		SetSynchDirty();
		//update visuals (server)
		UpdateVisuals();
	}

	override void OnPartDismantledServer( notnull Man player, string part_name, int action_id )
	{
		super.OnPartDismantledServer( player, part_name, action_id );
		//update visuals (server)
		if (IsBuilt()){
			m_IsBuilt = true;
		} else {
			m_IsBuilt = false;
		}
		SetSynchDirty();
		UpdateVisuals();
	}

	override void OnPartDestroyedServer( Man player, string part_name, int action_id, bool destroyed_by_connected_part = false )
	{
		super.OnPartDestroyedServer( player, part_name, action_id );
		//update visuals (server)
		if (IsBuilt()){
			m_IsBuilt = true;
		} else {
			m_IsBuilt = false;
		}
		SetSynchDirty();
		UpdateVisuals();
	}

	//--- ACTION CONDITIONS
	//returns dot product of player->construction direction based on existing/non-existing reference point
	override bool IsFacingPlayer( PlayerBase player, string selection )
	{
		vector fence_pos = GetPosition();
		vector player_pos = player.GetPosition();
		vector ref_dir = GetDirection();

		//vector fence_player_dir = player_pos - fence_pos;
		vector fence_player_dir = player.GetDirection();
		fence_player_dir.Normalize();
		fence_player_dir[1] = 0; 	//ignore height

		ref_dir.Normalize();
		ref_dir[1] = 0;			//ignore height

		if ( ref_dir.Length() != 0 )
		{
			float angle = Math.Acos( fence_player_dir * ref_dir );

			if ( angle >= MAX_ACTION_DETECTION_ANGLE_RAD )
			{
				return true;
			}
		}

		return false;
	}

	override bool IsFacingCamera( string selection )
	{
		vector ref_dir = GetDirection();
		vector cam_dir = GetGame().GetCurrentCameraDirection();

		//ref_dir = GetGame().GetCurrentCameraPosition() - GetPosition();
		ref_dir.Normalize();
		ref_dir[1] = 0;		//ignore height

		cam_dir.Normalize();
		cam_dir[1] = 0;		//ignore height

		if ( ref_dir.Length() != 0 )
		{
			float angle = Math.Acos( cam_dir * ref_dir );

			if ( angle >= MAX_ACTION_DETECTION_ANGLE_RAD )
			{
				return true;
			}
		}

		return false;
	}
	override bool IsPlayerInside( PlayerBase player, string selection )
	{

		if ( !HasProperDistance( "center", player ) && !HasProperDistance( "center2", player ) && !HasProperDistance( "center3", player ) )
		{
			return true;
		}

		return true;
	}
	override bool HasProperDistance( string selection, PlayerBase player )
	{
		if ( MemoryPointExists( selection ) )
		{
			vector selection_pos = ModelToWorld( GetMemoryPointPos( selection ) );
			float distance = vector.Distance( selection_pos, player.GetPosition() );
			if ( distance >= 4 )
			{
				return true;
			}
		}

		return true;
	}

	bool HasProperDistanceDestory( string selection, PlayerBase player )
	{
		if ( MemoryPointExists( selection ) )
		{
			vector selection_pos = ModelToWorld( GetMemoryPointPos( selection ) );
			float distance = vector.Distance( selection_pos, player.GetPosition() );
			if ( distance >= 4 )
			{
				return true;
			}
		}
		return true;
	}

};