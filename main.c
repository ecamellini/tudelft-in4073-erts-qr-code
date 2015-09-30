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
#include "filter.h"

//static allocation of memmory for malloc calls
char malloc_memory[1024];
int malloc_memory_size = 1024;

typedef struct telemetryData{
	unsigned int avgLoopTime;
	unsigned int maxLoopTime;
	unsigned int MainState;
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
	LazyTimer com_timeout_timer, performance_timer, telemetry_timer, led_timer;
	telemetryData telMsg;

	int i = 0;
	int j = 0;
	int size = 0;

	unsigned int totalLoopTime = 0;
	unsigned int loopTimeArray[128] = {0};
	unsigned short maxLoopTime = 0;
	bool sendTelemetry = false;

	filter_init();
	uart_init();
	Engines_init();
	initTimer(&performance_timer);
	initTimer(&com_timeout_timer);
	initTimer(&telemetry_timer);
	initTimer(&led_timer);

	j = 1;
	initStatemachine();

	// start the fireworks
	ENABLE_INTERRUPT(INTERRUPT_GLOBAL);

	debug_printf("Communication established!");

	while(1){
		runTimer_us(&performance_timer,1000000);

		if(protocol_parse_message()){
			ResetTimer(&com_timeout_timer);
			led_toggle(LED_PC_COMM);
		}
		else{
			if(runTimer(&com_timeout_timer, 500)) {
				led_off(LED_PC_COMM);
				PANIC();
			}
		}

		if(runTimer(&led_timer, 1000)) {
			led_toggle(LED_1S_RATE);
			ResetTimer(&led_timer);
		}

		RunStateMachine();

    	if(SensorLoggerStatus() == LOGGING){
    		while((SensorLoggerRun()) && (j++ < 4)); /*log 5 most recent values or up to date*/
    		j = 0;
    	}

		/*gather data to send via telemetry at 4 Hz*/
		if(runTimer(&telemetry_timer,250)){
			telMsg.avgLoopTime = totalLoopTime >> 7;
			telMsg.maxLoopTime = maxLoopTime;
			telMsg.currActualRoll = getCurrRoll();
			telMsg.currActualPich = getCurrPitch();
			telMsg.currActualYaw = getCurrYaw();
			telMsg.engine1 = getEngine1();
			telMsg.engine2 = getEngine2();
			telMsg.engine3 = getEngine3();
			telMsg.engine4 = getEngine4();
			telMsg.MainState = getMainState();
			maxLoopTime = 0;

			ResetTimer(&telemetry_timer);
			sendTelemetry = true;
		}

		/*send telemetry if place in buffer*/
		if((uart_buffer_space() > 30) && (sendTelemetry)){
			protocol_send_new_message(TYPE_TELEMTERY, sizeof(telemetryData),&telMsg);
			sendTelemetry = false;
			led_toggle(LED_DEBUG);
		}

		/*this part calculates the average and max loop times*/
		totalLoopTime -= loopTimeArray[i];
		loopTimeArray[i] = TimePassed_us(&performance_timer);
		totalLoopTime += loopTimeArray[i];

		if(loopTimeArray[i] > maxLoopTime){
			maxLoopTime = loopTimeArray[i];
		}

		(i == 127) ? (i = 0) : (i++);
		ResetTimer(&performance_timer);
	}



	DISABLE_INTERRUPT(INTERRUPT_GLOBAL);
	return 0;
}
