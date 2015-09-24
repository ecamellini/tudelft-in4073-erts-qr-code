#include "../EngineControl/EngineControl.h"
#include "../EngineControl/MathMacros.h"
#include "../debug.h"
#include "../engines.h"



static short roll = 0; 	/*side angle - min = -45 degrees, max = 45 degrees*/
static short pitch = 0; 	/*forward/backward angle - min = -45 degrees, max = 45 degrees*/
static short yaw = 0; 	/*twist - min = turn left, max is turn right*/
static short lift = 0;


void SetControls(short Roll, short Pitch, short Yaw, short Lift) {
	roll = Roll >> 8;	/*max +128, min -128*/
	pitch = Pitch >> 8;	/*max +128, min -128*/
	yaw = Yaw >> 8;		/*max +128, min -128*/
	lift = Lift >> 5; 	/*max +1023, min 0*/

	CLAMP(lift,0,0x3ff);
}

/*should run @ an set interval*/
/*anti stalling is handled by the motor cotroller itself*/
void RunManualControl(void){

	/*ensure no negative value for lift*/
	int ae1 = lift;
	int ae2 = lift;
	int ae3 = lift;
	int ae4 = lift;

	ae2 += roll;
	ae4 -= roll;

	ae1 += pitch;
	ae3 -= pitch;

	ae1 -= yaw;
	ae3 -= yaw;
	ae2 += yaw;
	ae4 += yaw;

	CLAMP(ae1,0,0x3ff);
	CLAMP(ae2,0,0x3ff);
	CLAMP(ae3,0,0x3ff);
	CLAMP(ae4,0,0x3ff);

	SetEngineValues(ae1, ae2, ae3, ae4);
}

short controlsZero() {
	return (roll == 0 && pitch == 0 && yaw == 0 && lift == 0);
}

void printControlValues() {
	debug_printf("controls: %d %d %d %d \n\r", roll, pitch, yaw, lift);
}

short getCurrRoll(void){
	return roll;
}

short getCurrPitch(void){
	return pitch;
}

short getCurrYaw(void){
	return yaw;
}

#ifdef __linux_DEBUG__
int main(void){

	return 0;
}


#endif
