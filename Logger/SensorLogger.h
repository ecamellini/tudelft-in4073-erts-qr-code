#ifndef _500HzLOGGER_H_GUARD_
#define _500HzLOGGER_H_GUARD_
#include "../main.h"

typedef struct Log500Hz{
	unsigned int time;
	short sensor[6];
} Log500Hz;

void SensorLoggerRun(void);
bool SensorLoggerStatus(void);
void SensorLoggerStart(void);
void SensorLoggerSendLog(void);

#endif
