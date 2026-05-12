modded class Hologram
{
	override void EvaluateCollision(ItemBase action_item = null)
	{	
		vector playerPos = m_Player.GetPosition();
		if (playerPos[1] > UNDERGOUNDBASE_OFFESETHEIGHT_MIN ){ //Temp fix till can think of something better
			if ( m_Projection.IsInherited( GardenPlot ))
				SetIsColliding(true);
			else
				SetIsColliding(false);
		} else {
			super.EvaluateCollision(action_item);
		}
	}
}