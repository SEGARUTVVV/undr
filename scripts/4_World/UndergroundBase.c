class UndergroundBase extends ItemBase {

	protected UndergroundHatch m_hatch;
	protected ref OpenableBehaviour m_Openable;
	protected UndergroundTrigger m_uTrigger;

	protected bool m_LightEnabled = false;
	protected int m_Hatch_b1 = 0;
	protected int m_Hatch_b2 = 0;
	protected int m_Hatch_b3 = 0;
	protected int m_Hatch_b4 = 0;
	protected string m_Owner_GUID = "";

	protected bool m_HasRefreshed = false;

	protected int slot_Lantern = InventorySlots.INVALID;

	void UndergroundBase(){

		m_Openable = new OpenableBehaviour(false);
		RegisterNetSyncVariableBool("m_Openable.m_IsOpened");
		RegisterNetSyncVariableBool("m_IsSoundSynchRemote");
		RegisterNetSyncVariableBool("m_LightEnabled");
		
		if (GetGame().IsServer()){
			SetAllowDamage(false);
		}
		m_uTrigger = UndergroundTrigger.Cast(GetGame().CreateObjectEx("UndergroundTrigger",this.GetPosition(), ECE_LOCAL));
		autoptr JsonUndergroundAreaTriggerData data = GetDarknessTriggerData();
	
		vector extMax = data.GetSize() * 0.5;
		vector extMin = -extMax;
		m_uTrigger.Init(data);
		m_uTrigger.SetExtents(extMin, extMax);
		AddChild(m_uTrigger,-1);
		slot_Lantern = InventorySlots.GetSlotIdFromString("Att_GasLamp");
		
	}

	JsonUndergroundAreaTriggerData GetDarknessTriggerData(){
		autoptr JsonUndergroundAreaTriggerData data = new JsonUndergroundAreaTriggerData();
		data.EyeAccommodation = 0.002;
		vector pos = this.GetPosition();
		data.Position = {pos[0],pos[1],pos[2]};
		vector ori = this.GetOrientation();
		data.Orientation = {ori[0],ori[1],ori[2]};
		data.Size = {45.5,20.0,45.5};
		data.InterpolationSpeed = 1;
		return data;
	}
	
	void ~UndergroundBase()
	{
		if (m_uTrigger)
		{
			GetGame().ObjectDeleteOnClient(m_uTrigger);
		}
	}

	string GetLocalTempClassName(){
		return "UndergroundBaseLv2Temp";
	}

	UndergroundBase UpgradeTo(string ClassName){
		UndergroundBase newBase = UndergroundBase.Cast(GetGame().CreateObject(ClassName,this.GetPosition()));
		newBase.SetPosition(GetPosition());
		newBase.SetOrientation(this.GetOrientation());

		m_hatch.SetNewBase(newBase);

		EntityAI latern = GetInventory().FindAttachment(slot_Lantern);
		if (latern){
			newBase.GetInventory().TakeEntityAsAttachment(InventoryMode.SERVER,latern);
		}
		GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(GetGame().ObjectDelete,330,false,this);

		return newBase;
	}

	void SetHatch(UndergroundHatch hatch){
		Class.CastTo(m_hatch,hatch);
		float lifetime = m_hatch.GetLifetime();
		SetLifetime(lifetime);
	}

	bool TeleportToHatch(DayZPlayer player){
		if (!m_hatch){
			#ifdef UNIVERSALAPI
			UUtil.SendNotification("Error"," Can't find hatch please contact an admin", player.GetIdentity());
			#endif
			return false;
		}
		if (!m_HasRefreshed){
			m_HasRefreshed = true;
			GetCEApi().RadiusLifetimeReset(GetPosition(),10);
		}
		vector pos = m_hatch.GetSpawnPos();
		player.SetPosition(pos);

		return true;
	}


	vector GetSpawnPos(){
		if (MemoryPointExists("spawnpoint")){
			return ModelToWorld(GetMemoryPointPos("spawnpoint"));
		}
		return vector.Zero;

		//return ModelToWorld(Vector(0.524414, 0.003662, -0.465332));
	}


	override void AfterStoreLoad()
	{
		super.AfterStoreLoad();

		if (m_Hatch_b1 != 0 && m_Hatch_b2 != 0 && m_Hatch_b3 != 0 && m_Hatch_b4 != 0){
			m_hatch =  UndergroundHatch.Cast(GetGame().GetEntityByPersitentID(m_Hatch_b1,m_Hatch_b2,m_Hatch_b3,m_Hatch_b4));
			if (!m_hatch){
				//Error2("UnderGround Bases", "Base could not locate hatch");
			} else {
				m_hatch.SetBase(UndergroundBase.Cast(this));
			}
		} else {
			Error2("UnderGround Bases", "Base doesn't have hatch persitance Ids set");
		}
	}

	void SetHatchIds(int b1, int b2, int b3, int b4){
		m_Hatch_b1 = b1;
		m_Hatch_b2 = b2;
		m_Hatch_b3 = b3;
		m_Hatch_b4 = b4;
	}

	override bool OnStoreLoad(ParamsReadContext ctx, int version)
	{
		if ( !super.OnStoreLoad( ctx, version ) ) {
			return false;
		}
		if (!ctx.Read( m_Hatch_b1 )) {
			return false;
		}
		if (!ctx.Read( m_Hatch_b2 )) {
			return false;
		}
		if (!ctx.Read( m_Hatch_b3 )) {
			return false;
		}
		if (!ctx.Read( m_Hatch_b4 )) {
			return false;
		}
		if (!ctx.Read( m_Owner_GUID )) {
			return false;
		}
		if (!ctx.Read( m_LightEnabled )) {
			return false;
		}

		bool opened;
		if ( version >= 110 && !ctx.Read( opened ) ) {
			return false;
		}
		if ( opened ) {
			OpenLoad();
		}
		else {
			CloseLoad();
		}

		return true;
	}

	override void OnStoreSave(ParamsWriteContext ctx)
	{
		super.OnStoreSave(ctx);
		ctx.Write( m_Hatch_b1 );
		ctx.Write( m_Hatch_b2 );
		ctx.Write( m_Hatch_b3 );
		ctx.Write( m_Hatch_b4 );
		ctx.Write( m_Owner_GUID );
		ctx.Write( m_LightEnabled );
		ctx.Write( m_Openable.IsOpened() );
	}

	override bool CanDisplayCargo() {
		return false;
	}
	override bool CanPutInCargo( EntityAI parent )
	{
		return false;
	}
	override bool CanPutAsAttachment( EntityAI parent )
	{
		return false;
	}
	override bool CanPutIntoHands( EntityAI parent )
	{
		return false;
	}
	override bool IsTakeable(){
		return false;
	}

	override void EEInit()
	{
		super.EEInit();		
	}

	override void Open()
	{
		m_Openable.Open();
		SoundSynchRemote();
		SetSynchDirty();
		UpdateVisualState();
	}

	void OpenLoad()
	{
		m_Openable.Open();
		SetSynchDirty();
		UpdateVisualState();
	}

	override void Close()
	{
		m_Openable.Close();
		SoundSynchRemote();
		SetSynchDirty();
		UpdateVisualState();
	}

	void CloseLoad()
	{
		m_Openable.Close();
		SetSynchDirty();
		UpdateVisualState();
	}

	override bool IsOpen()
	{
		return m_Openable.IsOpened();
	}

	void UpdateVisualState()
    {
        if ( IsOpen() )
        {
            SetAnimationPhase("doors1",1);
        }
        else
        {
            SetAnimationPhase("doors1",0);
        }
    }

	bool IsUndergroundLightOn()
	{
		return m_LightEnabled;
	}

	void ToggleUndergroundLighting()
	{
		m_LightEnabled = !m_LightEnabled;
		SetSynchDirty();
	}

	override void SetActions() {
		super.SetActions();
		AddAction(ActionExitBase);
		AddAction(ActionCPBSOpen);
		AddAction(ActionCPBSClose);
	}
};