#include "SensorLogger.h"
#include "../main.h"
#include "x32.h"
#include "../protocol.h"
#include "../uart.h"
#include "../debug.h"
#include "../filter.h"

Log500Hz Log[10*500];
Log500Hz * LogPtr = &Log[0];
LoggerStatus logStatus = IDLE;
uint16_t readIndex;

LoggerStatus SensorLoggerStatus(void){
	return logStatus;
}

/*returns false if no new sample was available*/
bool SensorLoggerRun(void){
	if(readIndex != FilterWriteIndex){
		if(LogPtr < &Log[5000]){
			LogPtr->time = timestamps[readIndex];
			LogPtr->sensor[0] = filterOutput[0][readIndex];
			LogPtr->sensor[1] = filterOutput[1][readIndex];
			LogPtr->sensor[2] = filterOutput[2][readIndex];
			LogPtr->sensor[3] = filterOutput[3][readIndex];
			LogPtr->sensor[4] = filterOutput[4][readIndex];
			LogPtr->sensor[5] = filterOutput[5][readIndex];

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
		debug_printf("Sending log, %d lines to go...",&Log[5000] - LogPtr);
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
	}

	if((LogPtr < &Log[5000]) && (logStatus == SENDING)){
		if(uart_buffer_space() > BUFFERSIZE/2)
		{
			/*send log line*/
			protocol_send_new_message(TYPE_LOG_SENSORS, msgSize, (void *)LogPtr);
			//use debug_printf to send debug info using the protocol to the pc program

			LogPtr++;
		}
	}

	/*done sending log*/
	if(LogPtr == &Log[5000]){
		logStatus = IDLE;
		debug_printf("done sending log");
	}
	return logStatus;
}
