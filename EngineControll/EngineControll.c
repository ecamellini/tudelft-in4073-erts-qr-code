#include "EngineControll.h"
#include "MathMacros.h"
#include "../engines.h"
#include "../debug.h"


static short roll = 0; 	/*side angle - min = -45 degrees, max = 45 degrees*/
static short pitch = 0; 	/*forward/backward angle - min = -45 degrees, max = 45 degrees*/
static short yaw = 0; 	/*twist - min = turn left, max is turn right*/
static short lift = 0;


void SetControlls(short Roll, short Pitch, short Yaw, short Lift){
	roll = Roll >> 7;	/*max +255, min -255*/
	pitch = Pitch >> 7;	/*max +255, min -255*/
	yaw = Yaw >> 7;		/*max +255, min -255*/
	lift = Lift >> 5; 	/*max +1023, min 0*/

	CLAMP(lift,0,0x3ff);
}

/*should run @ an set interval*/
/*anti stalling is handled by the motor cotroller itself*/
void RunManualControll(void){

	/*ensure no negative value for lift*/
	int ae1 = lift;
	int ae2 = lift;
	int ae3 = lift;
	int ae4 = lift;

	ae2 += roll;
	ae4 -= roll;

	ae1 += pitch;
	ae3 -= pitch;

	ae1 += yaw;
	ae3 += yaw;
	ae2 -= yaw;
	ae4 -= yaw;

	CLAMP(ae1,0,0x3ff);
	CLAMP(ae2,0,0x3ff);
	CLAMP(ae3,0,0x3ff);
	CLAMP(ae4,0,0x3ff);

	SetEngineValues(ae1,ae2,ae3,ae4);
	debug_printf("%d %d %d %d\n\r", ae1,ae2,ae3,ae4);
}

#ifdef __linux_DEBUG__
int main(void){

	return 0;
}


#endif
