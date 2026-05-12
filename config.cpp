class CfgPatches
{
	class UndergroundBases
	{
		units[]={};
		requiredVersion=0.1;
		requiredAddons[]=
		{
			"DZ_Data"
		};
	};
};

class CfgMods
{
	class UndergroundBases
	{
		dir = "UndergroundBases";
		picture = "";
		action = "";
		hideName = 1;
		hidePicture = 1;
		name = "Underground Bases";
		credits = "";
		author = "DaemonForge, BullsEye, ChrisPBacon";
		authorID = "0";
		version = "1.0.0";
		extra = 0;
		type = "mod";
		dependencies[] = {"Game", "World", "Mission"};
		class defs
		{
			class gameScriptModule
			{
				value = "";
				files[] = {
					"CodeLock/scripts/Common",
					"UndergroundBases/scripts/3_Game"
					};
			};

			class worldScriptModule
			{
				value = "";
				files[] = {
					"CodeLock/scripts/Common",
					"UndergroundBases/scripts/4_World"
					};
			};

			class missionScriptModule
			{
				value = "";
				files[] = {
					"CodeLock/scripts/Common",
					"UndergroundBases/scripts/5_Mission"
				};
			};
		};
	};
};

class cfgVehicles
{
	class Inventory_Base;
	class BaseBuildingBase;
	class WoodenCrate;
	class UGB_ConcreteBlocks: WoodenCrate
	{
		scope=2;
		displayName="Concrete Bricks";
		descriptionShort="A pile of concrete bricks.";
		model="\UnderGroundBases\data\ConcreteBrick\UGB_ConcreteBlocks.p3d";
		bounding="BSphere";
		overrideDrawArea="3.0";
		handheld="true";
		carveNavmesh=1;
		physLayer="item_large";
		rotationFlags=2;
		weight=18000;
		itemSize[]={5,4};
		canBeSplit=1;
		varQuantityInit=1;
		varQuantityMin=0;
		varQuantityMax=5;
		varQuantityDestroyOnMin=1;
		varStackMax=5;
		lootCategory="Tools";
		inventorySlot[]=
		{
			"Material_BBP_Concrete_Brick_Pile"
		};
		class Cargo
		{
			itemsCargoSize[]={0,0};
			openable=0;
			allowOwnedCargoManipulation=0;
		};
		class AnimEvents
		{
			class SoundWeapon
			{
				class pickUpItemLight
				{
					soundSet="pickUpGardenLimeLight_SoundSet";
					id=796;
				};
				class pickUpItem
				{
					soundSet="pickUpGardenLime_SoundSet";
					id=797;
				};
				class drop
				{
					soundset="gardenlime_drop_SoundSet";
					id=898;
				};
			};
		};
	};
	class UndergroundHatch : BaseBuildingBase
	{
		scope=2;
		displayName="Underground Hatch";
		descriptionShort="";
		model="UndergroundBases\data\Hatch.p3d";
		weight=1100;
		itemSize[]={4,3};
		physLayer = "item_large";
		carveNavmesh=1;
		itemBehaviour=0;
		heavyItem=1;
		slopeTolerance = 0.93;
		bounding="BSphere";
		overrideDrawArea="3.0";
		handheld="false";
		lootCategory="Crafted";
		createProxyPhysicsOnInit="false";
		rotationFlags=2;
		createdProxiesOnInit[]=
		{
			"dirt"
		};
		attachments[]=
		{
			"Att_CombinationLock",
			"CamoNet",
			"Material_WoodenPlanks",
			"Material_L1_WoodenPlanks",
			"Material_Nails",
			"Material_FPole_WoodenLog2"
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=1000;
					healthLevels[]=
					{
						{
							1.0, { "" }
						},
						{
							0.69999999, { "" }
						},
						{
							0.5, { "" }
						},
						{
							0.30000001, { "" }
						},

						{
							0.0, { "" }
						}
					};
				};
			};
			class GlobalArmor
			{
				class FragGrenade
				{
					class Health
					{
						damage=0;
					};
					class Blood
					{
						damage=0;
					};
					class Shock
					{
						damage=0;
					};
				};
			};
			class DamageZones
			{
				class Body
				{
					class Health
					{
						displayName="Base";
						hitpoints=1000;
						transferToGlobalCoef=0;
						healthLevels[]=
						{
							{
								1.0,{"DZ\gear\camping\data\fence_pile_of_planks.rvmat"}
							},
							{
								0.69999999,{"DZ\gear\camping\data\fence_pile_of_planks.rvmat"}
							},
							{
								0.5,{"DZ\gear\camping\data\fence_pile_of_planks_damage.rvmat"}
							},
							{
								0.30000001,{"DZ\gear\camping\data\fence_pile_of_planks_damage.rvmat"}
							},
							{
								0.0,{"DZ\gear\camping\data\fence_pile_of_planks_destruct.rvmat"}
							}
						};
					};
					class ArmorType
					{
						class Projectile
						{
							class Health
							{
								damage=0;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class Melee
						{
							class Health
							{
								damage=0;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class FragGrenade
						{
							class Health
							{
								damage=0;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
					};
					componentNames[]=
					{
						"dirt"
					};
					fatalInjuryCoef=-1;
				};
				class Base
				{
					class Health
					{
						displayName="Hatch";
						hitpoints=1500;
						transferToGlobalCoef=0;
						healthLevels[]=
						{

							{
								1.0,{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							},

							{
								0.69999999,{
									"DZ\gear\camping\data\fence_pile_of_planks_worn.rvmat"
								}
							},

							{
								0.5,{
									"DZ\gear\camping\data\fence_pile_of_planks_worn.rvmat"
								}
							},

							{
								0.30000001,{
									"DZ\gear\camping\data\fence_pile_of_planks_bdamage.rvmat"
								}
							},

							{
								0.0,{
									"DZ\gear\camping\data\fence_pile_of_planks_bdamage.rvmat"
								}
							}
						};
					};
					class ArmorType
					{
						class Projectile
						{
							class Health
							{
								damage=1;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class Melee
						{
							class Health
							{
								damage=0.64999998;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class FragGrenade
						{
							class Health
							{
								damage=50;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
					};
					componentNames[]=
					{
						"hatch"
					};
					fatalInjuryCoef=-1;
				};
			};
		};
		class GUIInventoryAttachmentsProps
		{
			class Dirt
			{
				name="Hatch";
				description="";
				attachmentSlots[]=
				{
					"Material_Nails",
					"Material_WoodenPlanks",
					"Material_L1_WoodenPlanks",
					"Material_FPole_WoodenLog2"
				};
				icon="set:dayz_inventory image:tf_stones";
				selection="wall";
			};
			class Locks
			{
				name="Locks";
				description="";
				attachmentSlots[]=
				{
					"Att_CombinationLock"
				};
				icon="set:dayz_inventory image:combolock";
				selection="wall";
			};
			class Attachments
			{
				name = "$STR_attachment_accessories";
				description = "";
				attachmentSlots[] = {"CamoNet"};
				icon = "set:dayz_inventory image:cat_fp_tents";
				view_index = 1;
			};
		};
		class AnimationSources
		{
			class AnimSourceShown
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0;
			};
			class AnimSourceHidden
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=1;
			};
			class AnimRotate
			{
				source="user";
				animPeriod=0.017999999;
				initPhase=0;
			};
			class CamoNet_Cover
			{
				source = "user";
				initPhase = 1;
				animPeriod = 0.2;
			};
			class Deployed: AnimSourceHidden
			{
			};
			class Base: AnimSourceHidden
			{
			};
		};
		class Construction
		{
			class wall
			{
				class Base
				{
					name="Base";
					is_base=1;
					id=1;
					required_parts[]={};
					conflicted_parts[]={};
					collision_data[]={};
					build_action_type=2;
					dismantle_action_type=2;
					material_type=2;
					class Materials
					{
						class Material1
						{
							type="WoodenPlank";
							slot_name="Material_WoodenPlanks";
							quantity=20;
						};
						class Material2
						{
							type="WoodenPlank";
							slot_name="Material_L1_WoodenPlanks";
							quantity=20;
						};
						class Material3
						{
							type="Nail";
							slot_name="Material_Nails";
							quantity=99;
						};
						class Material4
						{
							type="WoodenLog";
							slot_name="Material_FPole_WoodenLog2";
							quantity=6;
						};
					};
				};
			};
		};
	};	
	class UndergroundBase : Inventory_Base
	{
		scope=2;
		displayName="Underground Base";
		descriptionShort="";
		model="UnderGroundBases\data\L2\UndergroundBunkerL2.p3d";
		weight=1100000;
		itemSize[]={10,10};
		physLayer = "item_large";
		// carveNavmesh=1;
		// itemBehaviour=0;
		heavyItem=1;
		class AnimationSources
		{
			class Doors1
			{
				source = "user";
				initPhase = 0;
				animPeriod = 1;
			};
		};
	};
	class UndergroundBaseLv1 : UndergroundBase
	{
		scope=2;
		model="UnderGroundBases\data\L1\UndergroundL1.p3d";
		attachments[] = {
			"Att_GasLamp",
			"Material_Nails",
			"Material_WoodenPlanks",
			"Material_L1_WoodenPlanks",
			"Material_FPole_WoodenLog2",
			"Material_MetalSheets"
		};
		class GUIInventoryAttachmentsProps
		{
			class Upgrade
			{
				name="Upgrade";
				description="";
				attachmentSlots[]=
				{
					"Material_Nails",
					"Material_WoodenPlanks",
					"Material_L1_WoodenPlanks",
					"Material_FPole_WoodenLog2",
					"Material_MetalSheets"
				};
				icon="set:dayz_inventory image:cat_tf_log";
				selection="wall";
			};
			class Lighting
			{
				name="Lighting";
				description="";
				attachmentSlots[]=
				{
					"Att_GasLamp"
				};
				icon="set:dayz_inventory image:lightbulb";
				selection="wall";
			};

		};
	};
	class UndergroundBaseLv2 : UndergroundBase
	{
		scope=2;
		model="UnderGroundBases\data\L2\UndergroundBunkerL2.p3d";
		attachments[] = {
			"Att_GasLamp",
			"Material_Nails",
			"Material_BBP_Concrete_Brick_Pile",
			"Material_FPole_WoodenLog2",
			"Material_MetalSheets"
		};
		class GUIInventoryAttachmentsProps
		{
			class Upgrade
			{
				name="Upgrade";
				description="";
				attachmentSlots[]=
				{
					"Material_Nails",
					"Material_BBP_Concrete_Brick_Pile",
					"Material_FPole_WoodenLog2",
					"Material_MetalSheets"
				};
				icon="set:dayz_inventory image:cat_tf_log";
				selection="wall";
			};
			class Lighting
			{
				name="Lighting";
				description="";
				attachmentSlots[]=
				{
					"Att_GasLamp"
				};
				icon="set:dayz_inventory image:lightbulb";
				selection="wall";
			};
		};
	};
	class UndergroundBaseLv3 : UndergroundBase
	{
		scope=2;
		model="UnderGroundBases\data\L3\UndergroundBunkerL3.p3d";
		attachments[] = { "Att_GasLamp" };
		hiddenSelections[] = {"light1","light2"};
		class GUIInventoryAttachmentsProps
		{
			class Lighting
			{
				name="Lighting";
				description="";
				attachmentSlots[]=
				{
					"Att_GasLamp"
				};
				icon="set:dayz_inventory image:lightbulb";
				selection="wall";
			};
		};
	};

	class UndergroundBaseTemp : Inventory_Base
	{
		scope=1;
		physLayer = "item_large";
		carveNavmesh=1;
		heavyItem=1;
		model="UnderGroundBases\data\L2\UndergroundBunkerL2.p3d";
	};
	class UndergroundBaseLv1Temp : UndergroundBaseTemp
	{
		scope=1;
		model="UnderGroundBases\data\L1\UndergroundL1.p3d";
	};
	class UndergroundBaseLv2Temp : UndergroundBaseTemp
	{
		scope=1;
		model="UnderGroundBases\data\L2\UndergroundBunkerL2.p3d";
	};
	class UndergroundBaseLv3Temp : UndergroundBaseTemp
	{
		scope=1;
		model="UnderGroundBases\data\L3\UndergroundBunkerL3.p3d";
	};
	class PortableGasLamp : Inventory_Base
	{
		inventorySlot[]+=
        {
            "Att_GasLamp"
        };
	};
};

class CfgNonAIVehicles
{
    class ProxyAttachment;
    class Proxygaslight : ProxyAttachment
    {
        scope = 1;
        InventorySlot[] += {"Att_GasLamp"};
        model="\DZ\gear\cooking\gaslight.p3d";
    };
    class Proxycamonet : ProxyAttachment
    {
        scope = 1;
        InventorySlot="CamoNet";
		model="\dz\gear\camping\proxies\camonet.p3d";
    };
};



class CfgSlots
{
	class Slot_Att_GasLamp
	{
		name = "Att_GasLamp";
		displayName = "Gas Lamp";
		ghostIcon = "set:ugb_icons image:ugb_gaslamp";
	};	
	class Slot_Material_BBP_Concrete_Brick_Pile
	{
		name = "Material_BBP_Concrete_Brick_Pile";
		displayName = "Concrete Bricks";
		ghostIcon = "set:ugb_icons image:ugb_concretebrick";
	};
};
