#ifndef CALIBRATION_H
#define CALIBRATION_H
#include "main.h"

#undef EXTERN /*nessesary if more .h files with global declarations are in the code*/
#ifdef CALIBRATION_DEFENITION
#define EXTERN
#else
#define EXTERN extern
#endif

/*this value should be fixed point*/

EXTERN int sensor_offsets[6] = { 0, 0, 0, 0, 0, 0 };
EXTERN int sensorBaseOffsets[6] = { 500, 500, 400, 400, 400, 400};


void calibration_init(void);
void RunCalibration(void);
void print_offsets(void);
bool is_calibrated(void);
#endif
