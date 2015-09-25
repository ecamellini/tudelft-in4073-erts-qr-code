#ifndef _FILTER_H_GUARD_
#define _FILTER_H_GUARD_

#ifdef FILTER_GLOBAL_DEFENITIONS
#define EXTERN extern
#else
#define EXTERN
#endif

#define SENSOR_BUFFER_SIZE 100

EXTERN unsigned char SensorWriteIndex;
EXTERN short sensors[6][SENSOR_BUFFER_SIZE];
EXTERN unsigned int timstamps[SENSOR_BUFFER_SIZE];

EXTERN short filterOutput[6];


void filter_init(void);
int runButterworth1(void);

#endif
