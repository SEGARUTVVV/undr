//these spawn on client side to ensure you don't fall or see the sky
class UndergroundBaseTemp extends ItemBase {

	void UndergroundBaseTemp(){
		OnTempInit();
	}

	void OnTempInit(){
		GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(this.UBDeleteThisItem, 3 * 1000);
	}

	void UBDeleteThisItem(){
		GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).Call(GetGame().ObjectDelete,this);
	}

}
class UndergroundBaseLv3Temp extends UndergroundBaseTemp {


}

class UndergroundBaseLv2Temp extends UndergroundBaseTemp {


}
class UndergroundBaseLv1Temp extends UndergroundBaseTemp {



}