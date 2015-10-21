#ifndef CALIBRATION_H
#define CALIBRATION_H
#include "main.h"

#undef EXTERN /*nessesary if more .h files with global declarations are in the code*/
#ifdef CALIBRATION_DEFENITION
#define EXTERN
#else
#define EXTERN extern
#endif

#define CAL_NUM_SAMPLES	100

extern int sensor_offsets[];
extern int sensorBaseOffsets[];

void RunCalibration(void);
void print_offsets(void);
bool is_calibrated(void);
#endif
