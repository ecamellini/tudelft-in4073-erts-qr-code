#define FILTER_GLOBAL_DEFENITIONS
#include "filter.h"
#include "main.h"
#include "string.h"

void filter_init(void){
	memset(&sensors[0][0],0,sizeof(sensors));
	SensorWriteIndex = 0;
}

/*returns false if no new sample was availdable*/
bool runButterworth1(){
	const int b1 = 1;
	const int b2 = 1;
	const int a0 = 1;
	const int a1 = 1;
	const int a2 = 1;

	static unsigned char readIndex = 0;
	static int x1,x2,y0,y1,y2;
	int x0;

	if(readIndex != SensorWriteIndex){
		x0 = sensors[0][readIndex];
		filterOutput[0] = a0 * x0 + a1 * x1 + a2 * x2
					 	          - b1 * y1 + b2 * y2;
		x2 = x1;
		x1 = x0;
		y2 = y1;
		y1 = y0;

		(readIndex == SENSOR_BUFFER_SIZE-1)?(readIndex = 0):(readIndex++);
		return true;
	}
	else{
		return false;
	}
}
