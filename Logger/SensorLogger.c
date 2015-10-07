#include "SensorLogger.h"
#include "../main.h"
#include "x32.h"
#include "../protocol.h"
#include "../uart.h"
#include "../debug.h"
#include "../filter.h"
#include "../fixedpoint.h"

Log500Hz Log[LOG_SIZE];
Log500Hz * LogPtr = &Log[0];
LoggerStatus logStatus = IDLE;
unsigned char loggerReadIndex;
unsigned char dataIndex;
LogSelect logSelect = FILTERS;

LoggerStatus SensorLoggerStatus(void){
	return logStatus;
}

/*returns false if no new sample was available*/
bool SensorLoggerRun(void){
	if(logSelect == SENSORS)
	{
		dataIndex = SensorWriteIndex;
	}
	else if(logSelect == FILTERS)
	{
		dataIndex = filterReadIndex[0]; /*index should not matter, filers are syncronous*/
	}

	if(loggerReadIndex != dataIndex){
		if(LogPtr < &Log[LOG_SIZE]){
			LogPtr->time = timestamps[loggerReadIndex];
			if(LogPtr->time == 1310740){
				debug_printf("%d, %d", loggerReadIndex,dataIndex);
			}

			if(logSelect == SENSORS){
				LogPtr->sensor[0] = sensors[0][loggerReadIndex];
				LogPtr->sensor[1] = sensors[1][loggerReadIndex];
				LogPtr->sensor[2] = sensors[2][loggerReadIndex];
				LogPtr->sensor[3] = sensors[3][loggerReadIndex];
				LogPtr->sensor[4] = sensors[4][loggerReadIndex];
				LogPtr->sensor[5] = sensors[5][loggerReadIndex];
			}
			else if (logSelect == FILTERS){
				LogPtr->sensor[0] = (short) fp_int_i(fp_mul_fsi2(filterOutput[0][loggerReadIndex],100,10),10);
				LogPtr->sensor[1] = (short) fp_int_i(filterOutput[1][loggerReadIndex],10);
				LogPtr->sensor[2] = (short) fp_int_i(filterOutput[2][loggerReadIndex],10);
				LogPtr->sensor[3] = (short) fp_int_i(filterOutput[3][loggerReadIndex],10);
				LogPtr->sensor[4] = (short) fp_int_i(filterOutput[4][loggerReadIndex],10);
				LogPtr->sensor[5] = (short) fp_int_i(filterOutput[5][loggerReadIndex],10);
			}
			LogPtr++;

			(loggerReadIndex == SENSOR_BUFFER_SIZE -1) ? (loggerReadIndex = 0) : (loggerReadIndex++);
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
		debug_printf("Sending log, %d lines to go...",&Log[LOG_SIZE] - LogPtr);
}

void SensorLoggerStart(void){
	logStatus = LOGGING;
	LogPtr = &Log[0];

	if(logSelect == SENSORS)
	{
		loggerReadIndex = SensorWriteIndex;
	}
	else if(logSelect == FILTERS)
	{
		loggerReadIndex = filterReadIndex[0]; /*index should not matter, filers are syncronous*/
	}

	debug_printf("Started logging");
}

/*returns true if done sending full log*/
LoggerStatus SensorLoggerSendLog(void){
	int msgSize = sizeof(Log500Hz);

	if(logStatus == READY_TO_SEND){
		logStatus = SENDING;
		debug_printf("Start sending log");
	}

	if((LogPtr < &Log[LOG_SIZE]) && (logStatus == SENDING)){
		if(uart_outbuffer_space() > BUFFERSIZE/2)
		{
			/*send log line*/
			protocol_send_new_message(TYPE_LOG_SENSORS, msgSize, (void *)LogPtr);
			//use debug_printf to send debug info using the protocol to the pc program

			LogPtr++;
		}
	}

	/*done sending log*/
	if(LogPtr == &Log[LOG_SIZE]){
		logStatus = IDLE;
		debug_printf("done sending log");
	}
	return logStatus;
}
