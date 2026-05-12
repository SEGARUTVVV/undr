modded class Environment
{
	override protected float GetTemperatureHeightCorrection() {
		if (m_PlayerHeightPos >= UNDERGOUNDBASE_OFFESETHEIGHT_MIN){
			return 0;
		}
		return super.GetTemperatureHeightCorrection();
	}
}