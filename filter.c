#define FILTER_GLOBAL_DEFENITIONS
#include "filter.h"
#include "main.h"
#include "string.h"
#include "fixedpoint.h"
#include "calibration.h"

/*sample rate = 500Hz, 14 bit persions, 4 lowesest bit thrown away for speed*/
#define A0 0x00000040
#define A1 0x00000070
#define A2 0x00000040
#define B1 0xffff8b60
#define B2 0x00003590




void filter_init(void){
	memset(&sensors[0][0],0,sizeof(sensors));
	SensorWriteIndex = 0;
	cntr = 0;
}

/*returns false if no new sample was availdable*/
bool runButterworth_2_10(int SensorNr){
	static unsigned char readIndex = 0;
	static int x1[6];
	static int x2[6];
	static int y1[6];
	static int y2[6];

	int x0;

	if(readIndex != SensorWriteIndex){
		x0 = fp_from_int(sensors[SensorNr][readIndex],14) - sensor_offsets[SensorNr];
		filterOutput[SensorNr] = fp_mul_fp(A0, x0, 14)
								+fp_mul_fp(A1, x1[SensorNr], 14) + fp_mul_fp(A2 ,x2[SensorNr], 14)
					 			-fp_mul_fp(B1 ,y1[SensorNr], 14) + fp_mul_fp(B2, y2[SensorNr], 14);
		x2[SensorNr] = x1[SensorNr];
		x1[SensorNr] = x0;
		y2[SensorNr] = y1[SensorNr];
		y1[SensorNr] = filterOutput[SensorNr];

		(readIndex == SENSOR_BUFFER_SIZE-1)?(readIndex = 0):(readIndex++);
		cntr++;
		return true;
	}
	else{
		return false;
	}
}
