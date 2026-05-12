modded class PlayerBase
{
	void StandBackUp(){
		GetCommand_Move().ForceStance(DayZPlayerConstants.STANCEIDX_ERECT);
	}
};