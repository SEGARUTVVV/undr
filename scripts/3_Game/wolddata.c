modded class  WorldData
{
    override float GetBaseEnvTemperatureAtPosition(vector pos)
	{
		float terrainHeight = pos[1];
		if (terrainHeight >= UNDERGOUNDBASE_OFFESETHEIGHT_MIN){
			return m_EnvironmentTemperature;
		}
		return super.GetBaseEnvTemperatureAtPosition(pos);
	}
}