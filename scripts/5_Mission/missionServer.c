modded class MissionServer extends MissionBase
{
	override void OnInit()
	{
		super.OnInit();
		Print("[UndergroundBase] OnInit");
		GetUndergroundBaseConfig();
		GetRPCManager().AddRPC( "UGB", "RPCUndergroundBaseConfig", this, SingeplayerExecutionType.Both );
	}
	
	
	void RPCUndergroundBaseConfig( CallType type, ParamsReadContext ctx, PlayerIdentity sender, Object target )
	{
		PlayerIdentity RequestedBy = PlayerIdentity.Cast(sender);
		if (RequestedBy){
			GetRPCManager().SendRPC("UGB", "RPCUndergroundBaseConfig", new Param1< UndergroundBaseConfig >( GetUndergroundBaseConfig() ), true, RequestedBy);
		}
	}
	
}