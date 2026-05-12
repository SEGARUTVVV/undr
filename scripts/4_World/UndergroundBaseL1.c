class UndergroundBaseLv1 extends UndergroundBase {

	protected bool m_IsDugOut = false;

	protected ref EffectSound m_UGSoundLoop;
    protected ref EffectSound m_UGSoundLoop2;

	protected int slot_Nails = InventorySlots.INVALID;
	protected int slot_WoodenPlanks1 = InventorySlots.INVALID;
	protected int slot_WoodenPlanks2 = InventorySlots.INVALID;
	protected int slot_WoodenLog = InventorySlots.INVALID;
	protected int slot_MetalSheets = InventorySlots.INVALID;

	void UndergroundBaseLv1(){
		RegisterNetSyncVariableBool("m_IsDugOut");
		slot_Nails = InventorySlots.GetSlotIdFromString("Material_Nails");
		slot_WoodenPlanks1 = InventorySlots.GetSlotIdFromString("Material_WoodenPlanks");
		slot_WoodenPlanks2 = InventorySlots.GetSlotIdFromString("Material_L1_WoodenPlanks");
		slot_WoodenLog = InventorySlots.GetSlotIdFromString("Material_FPole_WoodenLog2");
		slot_MetalSheets = InventorySlots.GetSlotIdFromString("Material_MetalSheets");
	}

	bool CanUpgradeBase(){
		if (!IsDugOut()){
			return false;
		}
		ItemBase nails = ItemBase.Cast(GetInventory().FindAttachment(slot_Nails));
		ItemBase woodenplanks1 = ItemBase.Cast(GetInventory().FindAttachment(slot_WoodenPlanks1));
		ItemBase woodenplanks2 = ItemBase.Cast(GetInventory().FindAttachment(slot_WoodenPlanks2));
		ItemBase logs = ItemBase.Cast(GetInventory().FindAttachment(slot_WoodenLog));
		ItemBase metalsheets = ItemBase.Cast(GetInventory().FindAttachment(slot_MetalSheets));
		if (nails && woodenplanks1 && woodenplanks2 && logs && metalsheets){
			if (nails.GetQuantity() == 99 && woodenplanks1.GetQuantity() == 20 && woodenplanks2.GetQuantity() == 20 && logs.GetQuantity() == 6  && metalsheets.GetQuantity() == 20){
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
		return "UndergroundBaseLv1Temp";
	}
    
    override void EEInit()
    {
        if ( !GetGame().IsDedicatedServer() )
        {
            BunkerAmbientSoundOne();
            BunkerAmbientSoundTwo();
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
}
