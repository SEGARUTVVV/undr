class UndergroundBaseLv2 extends UndergroundBase 
{	
	protected bool m_IsDugOut = false;
	
	protected ref EffectSound m_UGSoundLoop;
    protected ref EffectSound m_UGSoundLoop2;
    protected ref EffectSound m_UGSoundLoop3;

	protected int slot_Nails = InventorySlots.INVALID;
	protected int Slot_Material_BBP_Concrete_Brick_Pile = InventorySlots.INVALID;
	protected int slot_WoodenLog = InventorySlots.INVALID;
	protected int slot_MetalSheets = InventorySlots.INVALID;

	void UndergroundBaseLv2(){
		RegisterNetSyncVariableBool("m_IsDugOut");
		slot_Nails = InventorySlots.GetSlotIdFromString("Material_Nails");
		Slot_Material_BBP_Concrete_Brick_Pile = InventorySlots.GetSlotIdFromString("Material_BBP_Concrete_Brick_Pile");
		slot_WoodenLog = InventorySlots.GetSlotIdFromString("Material_FPole_WoodenLog2");
		slot_MetalSheets = InventorySlots.GetSlotIdFromString("Material_MetalSheets");
	}

	bool CanUpgradeBase(){
		if (!IsDugOut()){
			return false;
		}
		ItemBase nails = ItemBase.Cast(GetInventory().FindAttachment(slot_Nails));
		ItemBase bricks = ItemBase.Cast(GetInventory().FindAttachment(Slot_Material_BBP_Concrete_Brick_Pile));
		ItemBase logs = ItemBase.Cast(GetInventory().FindAttachment(slot_WoodenLog));
		ItemBase metalsheets = ItemBase.Cast(GetInventory().FindAttachment(slot_MetalSheets));
		if (nails && bricks && logs && metalsheets){
			if (nails.GetQuantity() == 99 && bricks.GetQuantity() == 5 && logs.GetQuantity() == 6  && metalsheets.GetQuantity() == 20){
				return true;
			}
		}
		return false;
	}

	override bool CanDisplayAttachmentCategory(string category_name) {
        if (category_name  == "Upgrade" && GetGame().IsClient() && !IsDugOut()) {
            return false;
		}
        return super.CanDisplayAttachmentCategory(category_name);
    }

	bool IsDugOut(){
		return m_IsDugOut;
	}

	void SetDugOut(){
		m_IsDugOut = true;
		SetSynchDirty();
	}

	override string GetLocalTempClassName(){
		return "UndergroundBaseLv2Temp";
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