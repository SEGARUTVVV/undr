class CfgPatches
{
	class UG_Sounds
	{
		units[]={};
		weapons[]={};
		requiredVersion=0.1;
		requiredAddons[]=
		{
			"DZ_Data"
		};
	};
};
class CfgDestroy
{
	class BuildingHit
	{
		sound[]={};
	};
};

// class CfgVehicles
// {	class HouseNoDestruct;
// 	class UG_Spooky_Sound: HouseNoDestruct
// 	{
// 		scope=2;
// 		model="DZ\gear\consumables\smallstone.p3d";
// 	};
// 	class UG_Tunnel_Sound: HouseNoDestruct
// 	{
// 		scope=2;
// 		model="UnderGroundBases\SoundBox\UG_Tunnel_Sound.p3d";
// 	};
// 	class UG_WaterDripping_Sound: HouseNoDestruct
// 	{
// 		scope=2;
// 		model="DZ\gear\consumables\smallstone.p3d";
// 	};
// };

class CfgSoundShaders
{
	class Spooky_SoundShader
	{
		samples[]=
		{
			
			{
				"UnderGroundBases\Sounds\Spooky_Sound_Effects",
				1
			}
		};
		range=15;
		volume=3.0;
	};
	class UG_Tunnel_SoundShader
	{
		samples[]=
		{
			
			{
				"UnderGroundBases\Sounds\tunnel",
				1
			}
		};
		range=100;
		volume=0.5;
	};
	class UG_Tunnel_S_SoundShader
	{
		samples[]=
		{
			
			{
				"UnderGroundBases\Sounds\tunnel",
				1
			}
		};
		range=100;
		volume=1;
	};
	class UG_WaterDripping_SoundShader
	{
		samples[]=
		{
			
			{
				"UnderGroundBases\Sounds\waterdripping",
				1
			}
		};
		range=100;
		volume=1.5;
	};
	class UG_ReverbMetal_Hit_0_SoundShader
	{
		samples[]=
		{
			
			{
				"UnderGroundBases\Sounds\reverbmetal_hit_0",
				1
			}
		};
		range=35;
		volume=3.0;
	};
	class UG_ReverbMetal_Hit_1_SoundShader
	{
		samples[]=
		{
			
			{
				"UnderGroundBases\Sounds\reverbmetal_hit_1",
				1
			}
		};
		range=35;
		volume=4.0;
	};
	class UG_ReverbMetal_Hit_2_SoundShader
	{
		samples[]=
		{
			
			{
				"UnderGroundBases\Sounds\reverbmetal_hit_2",
				1
			}
		};
		range=35;
		volume=2.0;
	};
	class UG_ReverbMetal_Hit_3_SoundShader
	{
		samples[]=
		{
			
			{
				"UnderGroundBases\Sounds\reverbmetal_hit_3",
				1
			}
		};
		range=35;
		volume=4.0;
	};
	class UG_ReverbMetal_Hit_4_SoundShader
	{
		samples[]=
		{
			
			{
				"UnderGroundBases\Sounds\reverbmetal_hit_4",
				1
			}
		};
		range=35;
		volume=4.0;
	};
	class UG_ReverbMetal_Hit_5_SoundShader
	{
		samples[]=
		{
			
			{
				"UnderGroundBases\Sounds\reverbmetal_hit_5",
				1
			}
		};
		range=35;
		volume=4.0;
	};
	class UG_ReverbMetal_Hit_6_SoundShader
	{
		samples[]=
		{
			
			{
				"UnderGroundBases\Sounds\reverbmetal_hit_6",
				1
			}
		};
		range=35;
		volume=4.0;
	};
	class UG_ReverbMetal_Hit_7_SoundShader
	{
		samples[]=
		{
			
			{
				"UnderGroundBases\Sounds\reverbmetal_hit_7",
				1
			}
		};
		range=100;
		volume=4.0;
	};
};
class CfgSoundSets
{
	class Spooky_SoundSet
	{
		soundShaders[]=
		{
			"Spooky_SoundShader"
		};
	};
	class UG_ReverbMetal_Hit_0_SoundSet
	{
		soundShaders[]=
		{
			"UG_ReverbMetal_Hit_0_SoundShader"
		};
	};
	class UG_ReverbMetal_Hit_1_SoundSet
	{
		soundShaders[]=
		{
			"UG_ReverbMetal_Hit_1_SoundShader"
		};
	};
	class UG_ReverbMetal_Hit_2_SoundSet
	{
		soundShaders[]=
		{
			"UG_ReverbMetal_Hit_2_SoundShader"
		};
	};
	class UG_ReverbMetal_Hit_3_SoundSet
	{
		soundShaders[]=
		{
			"UG_ReverbMetal_Hit_3_SoundShader"
		};
	};
	class UG_ReverbMetal_Hit_4_SoundSet
	{
		soundShaders[]=
		{
			"UG_ReverbMetal_Hit_4_SoundShader"
		};
	};
	class UG_ReverbMetal_Hit_5_SoundSet
	{
		soundShaders[]=
		{
			"UG_ReverbMetal_Hit_5_SoundShader"
		};
	};
	class UG_ReverbMetal_Hit_6_SoundSet
	{
		soundShaders[]=
		{
			"UG_ReverbMetal_Hit_6_SoundShader"
		};
	};
	class UG_ReverbMetal_Hit_7_SoundSet
	{
		soundShaders[]=
		{
			"UG_ReverbMetal_Hit_7_SoundShader"
		};
	};
	class UG_Tunnel_SoundSet
	{
		soundShaders[]=
		{
			"UG_Tunnel_SoundShader"
		};
	};
	class UG_Tunnel_S_SoundSet
	{
		soundShaders[]=
		{
			"UG_Tunnel_S_SoundShader"
		};
	};
	class UG_WaterDripping_SoundSet
	{
		soundShaders[]=
		{
			"UG_WaterDripping_SoundShader"
		};
	};
};
