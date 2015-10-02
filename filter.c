#define FILTER_GLOBAL_DEFENITIONS
#include "filter.h"
#include "main.h"
#include "string.h"
#include "fixedpoint.h"

/*sample rate = 500Hz, 14 bit persions, 4 lowesest bit thrown away for speed*/
#define A0 0x00000040
#define A1 0x00000070
#define A2 0x00000040
#define B1 0xffff8b60
#define B2 0x00003590


#define fp_mul(A,B,P) ((A >> (P/2)) * (B >> (P/2)))

void filter_init(void){
	memset(&sensors[0][0],0,sizeof(sensors));
	SensorWriteIndex = 0;
	FilterWriteIndex = 0;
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
		x0 = sensors[SensorNr][readIndex] /*also minus calibration, but not implemented yet*/;
		filterOutput[SensorNr][readIndex] = fp_mul(A0, x0, 14)
								+fp_mul(A1, x1[SensorNr], 14) + fp_mul(A2 ,x2[SensorNr], 14)
					 			-fp_mul(B1 ,y1[SensorNr], 14) + fp_mul(B2, y2[SensorNr], 14);

		x2[SensorNr] = x1[SensorNr];
		x1[SensorNr] = x0;
		y2[SensorNr] = y1[SensorNr];
		y1[SensorNr] = filterOutput[SensorNr][readIndex];

		(readIndex == SENSOR_BUFFER_SIZE-1)?(readIndex = 0):(readIndex++);
		FilterWriteIndex = readIndex;
		return true;
	}
	else{
		return false;
	}
}
