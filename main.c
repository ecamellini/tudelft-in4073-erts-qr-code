#include "main.h"
#include "statemachine.h"
#include "engines.h"
#include "fixedpoint.h"
#include "pidcontroller.h"
#include "EngineControl/EngineControl.h"
#include "LazyTimer/LazyTimer.h"
#include "Logger/SensorLogger.h"
#include "uart.h"
#include "protocol.h"
#include "timer.h"
#include "debug.h"
#include <stdlib.h>
#include <stdio.h>
#include <x32.h>
#include "filter.h"

//static allocation of memmory for malloc calls
char malloc_memory[1024];
int malloc_memory_size = 1024;

typedef struct telemetryData{
	unsigned int avgLoopTime;
	unsigned int maxLoopTime;
	unsigned short currActualRoll;
	unsigned short currActualPich;
	unsigned short currActualYaw;
	unsigned short engine1;
	unsigned short engine2;
	unsigned short engine3;
	unsigned short engine4;

}telemetryData;


/**
 * main: the main control loop calls all the sub modules
 *
 */
int main() {
	LazyTimer debug_timer, com_timeout_timer, performance_timer;
	telemetryData telMsg;

	int i = 0;
	int j = 0;

	unsigned int totalLoopTime = 0;
	unsigned int loopTimeArray[64] = {0};
	unsigned short maxLoopTime = 0;
	unsigned short minLoopTime = 0x7FFF; /*dont want to take the risk the processor does not understand unsigned values*/


	filter_init();
	uart_init();
	Engines_init();
	initTimer(&performance_timer);
	initTimer(&com_timeout_timer);

	j = 1;
	initStatemachine();


	// start the fireworks
	ENABLE_INTERRUPT(INTERRUPT_GLOBAL);

	debug_printf("Communication established!\r\n");

	while(1){
		ResetTimer(&performance_timer);
		if(runTimer_us(&performance_timer,1000)){
			/*this should never happen or we have some very unexpected behaviour*/
		}

		if(protocol_parse_message()){
			ResetTimer(&com_timeout_timer);
		}
		else{
			if(runTimer(&com_timeout_timer, 500)) {
				PANIC();
			}
		}

		RunStateMachine();


		if(runTimer(&debug_timer, 500)) {
//			printControlValues();
//			printEngineValues();
			ResetTimer(&debug_timer);
		}

    	if(SensorLoggerStatus() == LOGGING){
    		while((SensorLoggerRun()) && (j++ < 4)); /*l/og 5 most recent values or up to date*/
    		j = 0;
    	}

//		totalLoopTime -= loopTimeArray[i];
//		loopTimeArray[i] = TimePassed_us(&performance_timer);
//		totalLoopTime += loopTimeArray[i];
//
//		if(loopTimeArray[i] < minLoopTime){
//			minLoopTime = loopTimeArray[i];
//		}
//
//		if(loopTimeArray[i] > maxLoopTime){
//			maxLoopTime = loopTimeArray[i];
//		}
//
//		if(i++ == 64){
//			i = 0;
//			telMsg.avgLoopTime = totalLoopTime >> 8;
//			telMsg.maxLoopTime = maxLoopTime;
//			telMsg.currActualRoll = getCurrRoll();
//			telMsg.currActualPich = getCurrPitch();
//			telMsg.currActualYaw = getCurrYaw();
//			telMsg.engine1 = getEngine1();
//			telMsg.engine1 = getEngine2();
//			telMsg.engine1 = getEngine3();
//			telMsg.engine1 = getEngine4();
//
//			if(uart_buffer_space() > BUFFERSIZE/2){
//				protocol_send_new_message(TYPE_TELEMTERY, sizeof(telemetryData),&telMsg);
//			}
//
//
//			maxLoopTime = 0;
//			minLoopTime = 0x7FFF;
//
//		}
	}

	DISABLE_INTERRUPT(INTERRUPT_GLOBAL);
	return 0;
}
