#include "SensorLogger.h"
#include "../main.h"
#include "x32.h"
#include "../protocol.h"
#include "../uart.h"
#include "../debug.h"

Log500Hz Log[10*500];
Log500Hz * LogPtr = &Log[0];
static LoggerStatus logStatus = IDLE;

LoggerStatus SensorLoggerStatus(void){
	return logStatus;
}

void SensorLoggerRun(void){
	if(LogPtr < &Log[5000]){
		LogPtr->time = X32_us_clock;
		LogPtr->sensor[0] =  X32_QR_s0;
		LogPtr->sensor[1] =  X32_QR_s1;
		LogPtr->sensor[2] =  X32_QR_s2;
		LogPtr->sensor[3] =  X32_QR_s3;
		LogPtr->sensor[4] =  X32_QR_s4;
		LogPtr->sensor[5] =  X32_QR_s5;

		LogPtr++;
	}
	else{
		logStatus = READY_TO_SEND;
		LogPtr = &Log[0];
	}
}

void printlogsendstatus(void){
	if(logStatus == SENDING)
	debug_printf("Sending log, %d of 5000",&Log[5000] - LogPtr);
}

void SensorLoggerStart(void){
	logStatus = LOGGING;
}

/*returns true if done sending full log*/
LoggerStatus SensorLoggerSendLog(void){
	int msgSize = 3 + sizeof(Log500Hz);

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
