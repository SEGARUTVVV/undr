modded class MissionGameplay extends MissionBase
{
	
	void MissionGameplay(){
		GetRPCManager().AddRPC( "UGB", "RPCUndergroundBaseConfig", this, SingeplayerExecutionType.Both );
	}
	
	override void OnMissionStart(){
		super.OnMissionStart();
		Print("[UndergroundBase][Client] Requesting Config From Server");
		GetRPCManager().SendRPC("UGB", "RPCUndergroundBaseConfig", new Param1< UndergroundBaseConfig >( NULL ), true, NULL);
	}
	
	
	void RPCUndergroundBaseConfig( CallType type,  ParamsReadContext ctx, PlayerIdentity sender, Object target )
	{
		Param1< UndergroundBaseConfig > data  //Player ID, Icon
		if ( !ctx.Read( data ) ) return;
		m_UndergroundBaseConfig = data.param1;
		Print("[UndergroundBase][Client] Config Received");
	}
}