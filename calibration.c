/*------------------------------------------------------------
* AUTHOR: Eric Camellini
*------------------------------------------------------------
*/
#define CALIBRATION_DEFENITION
#include "calibration.h"
#include "filter.h"
#include "debug.h"
#include "main.h"
#include "string.h"
#include "pidtester.h"
#include "fixedpoint.h"
#include "pidcontroller.h"


static bool isCalibrated = 0;

void calibration_init(void){
	memset(&sensor_offsets[0],0,sizeof(sensor_offsets));
	return;
}

/*__Author: Eric Camellini__
Takes the most recent filtered sensor values and puts them in the sensor_offsets
array that contains the offsets to take into account the calibration when using
sensor values. */
void RunCalibration(void){
    int i,j;
    int sumOfOutputs = 0;
    int oldCalibrationVal; /*nessesary for possible recalibration*/

    for(i = 0; i < 6; i++){
    	sumOfOutputs = 0;
    	oldCalibrationVal = sensor_offsets[i];
    	for(j = 0; j < 100; j++){
			#if TEST_MODE == SENSOR_DATA
    			sumOfOutputs += sensors[i][SensorWriteIndex];
			#else
    			sumOfOutputs += fp_int_si(filterOutput[i][j], 12) + oldCalibrationVal;
			#endif
	    }
	    sensor_offsets[i] = sumOfOutputs / 100;
    }
		print_offsets();
    isCalibrated = true;
}

/*__Author: Eric Camellini__
Prints the current sensor offsets. */
void print_offsets(void){
  int i;
  debug_printf("Current offsets: ");
  for(i = 0; i < 6; i++){
    debug_printf("%d ", fp_from_int(sensor_offsets[i],12));
  }
}


/*__Author: Eric Camellini__
Returns false if all the offsets are 0. */
bool is_calibrated(void){
  return isCalibrated;
}
