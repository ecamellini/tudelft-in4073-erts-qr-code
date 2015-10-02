#ifndef _FILTER_H_GUARD_
#define _FILTER_H_GUARD_
#include "main.h"


#ifdef FILTER_GLOBAL_DEFENITIONS
#define EXTERN
#else
#define EXTERN extern
#endif

#define SENSOR_BUFFER_SIZE 100

EXTERN unsigned char SensorWriteIndex;
EXTERN short sensors[6][SENSOR_BUFFER_SIZE];
EXTERN unsigned int timestamps[SENSOR_BUFFER_SIZE];

EXTERN int filterOutput[6][SENSOR_BUFFER_SIZE];
EXTERN unsigned char FilterWriteIndex;


void filter_init(void);
bool runButterworth_2_10(int SensorNr);

#endif
