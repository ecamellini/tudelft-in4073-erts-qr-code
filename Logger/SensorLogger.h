#ifndef _500HzLOGGER_H_GUARD_
#define _500HzLOGGER_H_GUARD_
#include "../main.h"

typedef struct Log500Hz{
	unsigned int time;
	short sensor[6];
} Log500Hz;

typedef enum {LOGGING, READY_TO_SEND, SENDING, IDLE} LoggerStatus;

void SensorLoggerRun(void);
LoggerStatus SensorLoggerStatus(void);
void SensorLoggerStart(void);
LoggerStatus SensorLoggerSendLog(void);

#endif
