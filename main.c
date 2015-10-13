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
#include "debug.h"
#include <stdlib.h>
#include <stdio.h>
#include "filter.h"
#include "calibration.h"
#include "Logger/status_logger.h"

//static allocation of memmory for malloc calls
char malloc_memory[1024];
int malloc_memory_size = 1024;

typedef struct telemetryData{
	unsigned int avgLoopTime;
	unsigned int maxLoopTime;
	unsigned int MainState;
	short currActualRoll;
	short currActualPich;
	short currActualYaw;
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
	LazyTimer com_timeout_timer, performance_timer, telemetry_timer, led_timer, log_timer;
	telemetryData telMsg;

	int i = 0;
	int j = 0;
	int size = 0;
	int filter1Cntr;

	unsigned int totalLoopTime = 0;
	unsigned int loopTimeArray[64] = {0};
	unsigned short maxLoopTime = 0;
	unsigned short minLoopTime = 0x7FFF; /*dont want to take the risk the processor does not understand unsigned values*/
	bool sendTelemetry = false;

	initTimer(&performance_timer);
	initTimer(&com_timeout_timer);
	initTimer(&telemetry_timer);
	initTimer(&led_timer);
	initTimer(&log_timer);

	calibration_init();
	filter_init();
	uart_init();
	Engines_init();

	j = 1;
	initStatemachine();

	// start the fireworks
	ENABLE_INTERRUPT(INTERRUPT_GLOBAL);

	debug_printf("Communication established!");

	while(1){
		ResetTimer(&performance_timer);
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

		// run all filters 5 times or until no new samples are available
		filter1Cntr = 0;
		while((runButterworth_2_10(0)) && (filter1Cntr++ < 4)); filter1Cntr = 0;
		while((runButterworth_2_10(1)) && (filter1Cntr++ < 4)); filter1Cntr = 0;
		while((runButterworth_2_10(2)) && (filter1Cntr++ < 4)); filter1Cntr = 0;
		while((runButterworth_2_10(3)) && (filter1Cntr++ < 4)); filter1Cntr = 0;
		while((runButterworth_2_10(4)) && (filter1Cntr++ < 4)); filter1Cntr = 0;
		while((runButterworth_2_10(5)) && (filter1Cntr++ < 4));

		RunStateMachine();

    if(SensorLoggerStatus() == LOGGING){
    	while((SensorLoggerRun()) && (j++ < 4)); /*log 5 most recent values or up to date*/
    	j = 0;
    }

		//FREQUENCY TO SET
		//if(runTimer(&log_timer,10)){
			if(status_logger_state() == LOGGING){
				log_status_line();
				//ResetTimer(&log_timer);
			}
		//}

		/*gather data to send via telemetry at 5 Hz*/
		if(runTimer(&telemetry_timer,250)){
			telMsg.avgLoopTime = totalLoopTime >> 6;
			telMsg.maxLoopTime = maxLoopTime;
			telMsg.currActualRoll = 150; //getCurrRoll();
			telMsg.currActualPich = 0; //getCurrPitch();
			telMsg.currActualYaw = -150; //getCurrYaw();
			telMsg.engine1 = getEngine1();
			telMsg.engine2 = getEngine2();
			telMsg.engine3 = getEngine3();
			telMsg.engine4 = getEngine4();
			telMsg.MainState = getMainState();
			maxLoopTime = 0;
			minLoopTime = 0x7FFF;

			ResetTimer(&telemetry_timer);
			sendTelemetry = true;
		}

		/*send telemetry if place in buffer*/
		if((uart_outbuffer_space() > 30) && (sendTelemetry)){
			protocol_send_new_message(TYPE_TELEMTERY, sizeof(telemetryData),&telMsg);
			sendTelemetry = false;
			led_toggle(LED_DEBUG);
		}

    	/*this part calculates the average, min and max loop times*/
		totalLoopTime -= loopTimeArray[i];
		loopTimeArray[i] = TimePassed_us(&performance_timer);
		totalLoopTime += loopTimeArray[i];

		if(loopTimeArray[i] < minLoopTime){
			minLoopTime = loopTimeArray[i];
		}

		if(loopTimeArray[i] > maxLoopTime){
			maxLoopTime = loopTimeArray[i];
		}

		if(i++ == 64){
			i = 0;
		}
	}

	DISABLE_INTERRUPT(INTERRUPT_GLOBAL);
	return 0;
}
