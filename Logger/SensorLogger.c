#include "SensorLogger.h"
#include "../main.h"
#include "x32.h"
#include "../protocol.h"
#include "../uart.h"
#include "../debug.h"
#include "../filter.h"

Log500Hz Log[SENSOR_LOGSIZE];
Log500Hz * LogPtr = &Log[0];
LoggerStatus logStatus = IDLE;
uint16_t readIndex;

LoggerStatus SensorLoggerStatus(void){
	return logStatus;
}

/*returns false if no new sample was available*/
bool SensorLoggerRun(void){
	if(readIndex != SensorWriteIndex){
		if(LogPtr < &Log[SENSOR_LOGSIZE]){
			LogPtr->time = timestamps[readIndex];
			LogPtr->sensor[0] = sensors[0][readIndex];
			LogPtr->sensor[1] = sensors[1][readIndex];
			LogPtr->sensor[2] = sensors[2][readIndex];
			LogPtr->sensor[3] = sensors[3][readIndex];
			LogPtr->sensor[4] = sensors[4][readIndex];
			LogPtr->sensor[5] = sensors[5][readIndex];

			LogPtr++;
			readIndex++;
			if(readIndex == 100){
				readIndex = 0;
			}
			
			return true;
		}
		else{
			debug_printf("Done logging");
			logStatus = READY_TO_SEND;
			LogPtr = &Log[0];
		}
	}

	return false

}

void printlogsendstatus(void){
	if(logStatus == SENDING)
		debug_printf("Sending log, %d lines to go...",&Log[SENSOR_LOGSIZE] - LogPtr);
}

void SensorLoggerStart(void){
	debug_printf("Start logging");
	logStatus = LOGGING;
	readIndex = SensorWriteIndex;
	debug_printf("Started logging");
}

/*returns true if done sending full log*/
LoggerStatus SensorLoggerSendLog(void){
	int msgSize = sizeof(Log500Hz);

	if(logStatus == READY_TO_SEND){
		logStatus = SENDING;
		debug_printf("Start sending log");
		debug_printf("size Log500Hz: %d", sizeof(Log500Hz));
	}

	if((LogPtr < &Log[SENSOR_LOGSIZE]) && (logStatus == SENDING)){
		if(uart_outbuffer_space() > BUFFERSIZE/2)
		{
			/*send log line*/
			protocol_send_new_message(TYPE_LOG_SENSORS, msgSize, (void *)LogPtr);

			//use debug_printf to send debug info using the protocol to the pc program
			LogPtr++;
		}
	}

	/*done sending log*/
	if(LogPtr == &Log[SENSOR_LOGSIZE]){
		logStatus = IDLE;
		debug_printf("done sending log");
	}
	return logStatus;
}
