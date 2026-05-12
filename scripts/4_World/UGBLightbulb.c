class UDG_BulbLight extends PointLightBase
{

	void UDG_BulbLight()
	{
		SetVisibleDuringDaylight(true);
		SetRadiusTo(7);
		SetSpotLightAngle(240);
		SetCastShadow(true);
		SetBrightnessTo(20.0);
		SetFadeOutTime(0.3);
		FadeIn(0.2);
		SetAmbientColor(0.9, 0.7, 0.3);
		SetDiffuseColor(0.9, 0.7, 0.3);
		SetFlickerAmplitude(0.90);
		SetFlickerSpeed(0.6);

		// SetVisibleDuringDaylight(true);
		// EnableHeatHaze(true);
		// SetBrightnessTo( 10.0 );
		// SetCastShadow(true);
		// SetAmbientColor(0.8, 0.9, 1.0);
		// SetDiffuseColor(0.8, 0.9, 1.0);
		// SetDancingShadowsAmplitude(0);
		// SetDancingShadowsMovementSpeed(0);
		// SetDisableShadowsWithinRadius(-1);
		// SetFadeOutTime(0);
	
		// SetFlareVisible(false);
		// SetFlickerSpeed(0.05);
		// SetFlickerAmplitude(0.05);

		//SetRadiusTo( 20 );
		//SetSpotLightAngle(240);

	}
}