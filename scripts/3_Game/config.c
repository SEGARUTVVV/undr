class UndergroundBaseConfig
{ 

	private static string UndergroundBaseConfigPATH = "$profile:\\UndergroundBases\\UndergroundBases.json";
	private static  string UndergroundBaseFolder = "$profile:\\UndergroundBases";

	//Default Values
	string ConfigVersion = "1";
	
	int HatchDigTime = 120; //Time it takes to dig the hatch
	int UpgradeDigTime = 120; //Time it takes to dig the upgrade in the base
	int UpgradeBuilTime = 20; //Time it takes to complete an upgrade
	int BaseBuildToolDamage = 25; //How much damage tools take with each action

		
	
	// Load config file or create default file if config doesn't exsit
	void Load(){
		if (GetGame().IsServer()){
		    #ifdef NO_GUI
			if (FileExist(UndergroundBaseConfigPATH)){ //If config exist load File
				JsonFileLoader<UndergroundBaseConfig>.JsonLoadFile(UndergroundBaseConfigPATH, this);
			}else{ //File does not exist create file
				
				HatchDigTime = 120; //Time it takes to dig the hatch
				UpgradeDigTime = 120; //Time it takes to dig the upgrade in the base
				UpgradeBuilTime = 20; //Time it takes to complete an upgrade
				BaseBuildToolDamage = 25; //How much damage tools take with each action

				Save();
			}
            #endif
		} else {
			Print("[UndergroundBase] Trying to load settings before they were received by the server.");
		}
		
	    if (!FileExist(UndergroundBaseFolder))
	    {
	       	Print("[UndergroundBase] '" + UndergroundBaseFolder + "' does not exist, creating...");
	        MakeDirectory(UndergroundBaseFolder);
	    }

	    JsonFileLoader<UndergroundBaseConfig>.JsonSaveFile(UndergroundBaseConfigPATH, this);
	}

	void Save(){
		JsonFileLoader<UndergroundBaseConfig>.JsonSaveFile(UndergroundBaseConfigPATH, this);
	}
};




ref UndergroundBaseConfig m_UndergroundBaseConfig;

//Helper function to return Config
static UndergroundBaseConfig GetUndergroundBaseConfig()
{
	if (!m_UndergroundBaseConfig)
	{
		Print("[UndergroundBase] Config Init");
		m_UndergroundBaseConfig = new UndergroundBaseConfig;
		m_UndergroundBaseConfig.Load();
	}
	return m_UndergroundBaseConfig;
   
};
