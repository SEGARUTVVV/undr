class UndergroundBaseLv3 extends UndergroundBase 
{
	override string GetLocalTempClassName(){
		return "UndergroundBaseLv3Temp";
	}

	protected ref EffectSound m_UGSoundLoop;
    protected ref EffectSound m_UGSoundLoop2;
    protected ref EffectSound m_UGSoundLoop3; 
       

	protected int m_LightBrightness = 25;

	protected UDG_BulbLight m_light1;
	protected UDG_BulbLight m_light2;


	void UndergroundBaseLv3()
	{

		if (ConfigIsExisting("UDGBrightness"))
		{
			m_LightBrightness = ConfigGetFloat("UDGBrightness");
		}
		GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(this.UpdateLighting,1);
	}

	override void OnVariablesSynchronized()
	{
		super.OnVariablesSynchronized();

		UpdateLighting();
	}

	void UpdateLighting()
	{
		if (IsUndergroundLightOn())
		{
			if (!m_light1)
			{
				m_light1 = UDG_BulbLight.Cast(ScriptedLightBase.CreateLight(UDG_BulbLight, vector.Zero));
				m_light1.AttachOnMemoryPoint(this, "light1");
				m_light1.SetBrightness(m_LightBrightness);
				m_light1.SetOrientation(Vector(0, -90, 0));
			}

			if (!m_light2)
			{
				m_light2 = UDG_BulbLight.Cast(ScriptedLightBase.CreateLight(UDG_BulbLight, vector.Zero));
				m_light2.AttachOnMemoryPoint(this, "light2");
				m_light2.SetBrightness(m_LightBrightness);
				m_light2.SetOrientation(Vector(0, -90, 0));
			}
		}
		if(!IsUndergroundLightOn()) {
			if (m_light1)
			{
				m_light1.FadeOut(0.5);
			}
			if (m_light2)
			{
				m_light2.FadeOut(0.5);
			}
		}
	}

    override void EEInit()
    {
        if ( !GetGame().IsDedicatedServer() )
        {
            BunkerAmbientSoundOne();
            BunkerAmbientSoundTwo();
            BunkerAmbientSoundThree();
        }
    }
    
    override void EEDelete(EntityAI parent)
    {
        if ( !GetGame().IsDedicatedServer() )
        {
            if ( m_UGSoundLoop )
            {
                SEffectManager.DestroyEffect(m_UGSoundLoop);
            }
            if ( m_UGSoundLoop2 )
            {
                SEffectManager.DestroyEffect(m_UGSoundLoop2);
            }
            if ( m_UGSoundLoop3 )
            {
                SEffectManager.DestroyEffect(m_UGSoundLoop3);
            }
        }
    }

	override void SetActions()
	{
		super.SetActions();

		AddAction(ActionToggleUndergroundBaseLight);
	}

    void BunkerAmbientSoundOne()
    {
        if ( !GetGame().IsDedicatedServer() )
        {
            vector selection_pos = ModelToWorld( GetMemoryPointPos( "tunnelsound" ) );
            m_UGSoundLoop = SEffectManager.PlaySound( "UG_Tunnel_SoundSet", selection_pos );
            m_UGSoundLoop.SetSoundLoop( true );
        }
    }
    
    void BunkerAmbientSoundTwo()
    {
        if ( !GetGame().IsDedicatedServer() )
        {
            vector selection_pos = ModelToWorld( GetMemoryPointPos( "wateramb" ) );
            m_UGSoundLoop2 = SEffectManager.PlaySound( "UG_WaterDripping_SoundSet", selection_pos );
            m_UGSoundLoop2.SetSoundLoop( true );
        }
    }
    
    void BunkerAmbientSoundThree()
    {
        if ( !GetGame().IsDedicatedServer() )
        {
            vector selection_pos = ModelToWorld( GetMemoryPointPos( "metalamb" ) );
            m_UGSoundLoop3 = SEffectManager.PlaySound( "UG_ReverbMetal_Hit_2_SoundSet", selection_pos );
            m_UGSoundLoop3.SetSoundLoop( true );
        }
    }

}