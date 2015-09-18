#include "SensorLogger.h"
#include "../main.h"
#include "x32.h"
#include "../protocol.h"

Log500Hz Log[10*500];
Log500Hz * LogPtr = &Log[0];

static int logStatus = 0;

bool SensorLoggerStatus(void){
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
		logStatus = false;
		LogPtr = &Log[0];
	}
}

void SensorLoggerStart(void){
	logStatus = true;
}

void SensorLoggerSendLog(void){
	int msgSize = 3 + sizeof(Log500Hz);

	if((LogPtr < &Log[5000]) && (logStatus != 0)){
		while(uart_buffer_space() > msgSize)
		{
			/*send log line*/
			protocol_send_new_message(TYPE_LOG_SENSORS, msgSize, (void *)&LogPtr);
			//use debug_printf to send debug info using the protocol to the pc program

			LogPtr++;
		}
	}
}
