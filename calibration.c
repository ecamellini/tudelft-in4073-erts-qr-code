/*------------------------------------------------------------
* AUTHOR: Eric Camellini
*------------------------------------------------------------
*/
#include "filter.h"
#include "debug.h"
#include "main.h"

short sensor_offsets[6] = { 0, 0, 0, 0, 0, 0 };



/*__Author: Eric Camellini__
Takes the most recent filtered sensor values and puts them in the sensor_offsets
array that contains the offsets to take into account the calibration when using
sensor values. */
void calibrate(){
  int i;
  for(i = 0; i < 6; i++){
      sensor_offsets[i] = sensors[i][SensorWriteIndex];
  }
}


/*__Author: Eric Camellini__
Prints the current sensor offsets. */
void print_offsets(){
  int i;
  debug_printf("Current offsets: ");
  for(i = 0; i < 6; i++){
    debug_printf("%d ", sensor_offsets[i]);
  }
  debug_printf("\n");
}


/*__Author: Eric Camellini__
Returns false if all the offsets are 0. */
bool is_calibrated(){
  int i;
  for(i = 0; i < 6; i++){
      if(sensor_offsets[i] != 0){
        return true;
      }
  }

  return false;
}
