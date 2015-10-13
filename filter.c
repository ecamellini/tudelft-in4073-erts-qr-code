#define FILTER_GLOBAL_DEFENITIONS
#include "filter.h"
#include "main.h"
#include "string.h"
#include "fixedpoint.h"
#include "calibration.h"
#include "debug.h"

/*sample rate = 500Hz, 10 bit persions*/
#define A0_2_10 0x00000004
#define A1_2_10 0x00000007
#define A2_2_10 0x00000004
#define B1_2_10 0xfffff8b6
#define B2_2_10 0x00000359

void filter_init(void){
	memset(&sensors[0][0],0,sizeof(sensors));
	memset(&filterOutput[0][0],0,sizeof(filterOutput));
	memset(&filterReadIndex[0],0,sizeof(filterReadIndex));

	memset(&x0[0],0,sizeof(x0));
	memset(&x1[0],0,sizeof(x1));
	memset(&x2[0],0,sizeof(x2));
	memset(&y1[0],0,sizeof(y1));
	memset(&y2[0],0,sizeof(y2));

	SensorWriteIndex = 0;
}

/*returns false if no new sample was availdable*/
bool runButterworth_2_10(int SensorNr){
	uint16_t readIndex = filterReadIndex[SensorNr]; /*loaded into variable for readabillety and speed*/

	if(readIndex != SensorWriteIndex){
		x0[SensorNr] = fp_from_int(sensors[SensorNr][readIndex],10) - sensor_offsets[SensorNr];

		filterOutput[SensorNr][readIndex] = fp_mul_fsi2(A0_2_10, x0[SensorNr], 10)
								           +fp_mul_fsi2(A1_2_10, x1[SensorNr], 10) + fp_mul_fsi2(A2_2_10 ,x2[SensorNr], 10)
					 			           -fp_mul_fsi2(B1_2_10 ,y1[SensorNr], 10) - fp_mul_fsi2(B2_2_10, y2[SensorNr], 10);
		x2[SensorNr] = x1[SensorNr];
		x1[SensorNr] = x0[SensorNr];
		y2[SensorNr] = y1[SensorNr];
		y1[SensorNr] = filterOutput[SensorNr][readIndex];

		(readIndex == SENSOR_BUFFER_SIZE-1)?(filterReadIndex[SensorNr] = 0):(filterReadIndex[SensorNr]++); /*writeback loaded readindex*/

		return true;
	}
	else{
		return false;
	}
}

void RunFilters(void){
	while(runButterworth_2_10(0));
//	while(runButterworth_2_10(1));
//	while(runButterworth_2_10(2));
//	while(runButterworth_2_10(3));
//	while(runButterworth_2_10(4));
//	while(runButterworth_2_10(5));
}
