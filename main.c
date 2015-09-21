#include "main.h"
#include "statemachine.h"
#include "engines.h"
#include "fixedpoint.h"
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

//static allocation of memmory for malloc calls
char malloc_memory[1024];
int malloc_memory_size = 1024;


/**
 * main: the main control loop calls all the sub modules
 *
 */
int main() {
	char c;
	int i, j;
	byte *message;
	MessageControl *message_control;
	struct teststr *test;
	LazyTimer parse_timer, debug_timer, com_timeout_timer;
	FixedPoint a, b;
	char dstr[10];

	uart_init();
	Engines_init();
	initTimer(&parse_timer);
	initTimer(&debug_timer);
	initTimer(&com_timeout_timer);

	j = 500;

	// start the fireworks
	ENABLE_INTERRUPT(INTERRUPT_GLOBAL);

	debug_printf("Communication established!\r\n");

	//todo implement sending real time telemetry data to computer (control response time, etc. see ass p. 5) -> should be implemented in e.g. engine controller
	//todo improve timeout measurement

	wait_init(TIMER_1, 10);
	wait_init(TIMER_2, 0);
	wait_init(TIMER_3, 500);

	/*
	message = malloc(sizeof(MessageControl));
	message_control = (MessageControl *)message;

	message_control->lift = 0x15;
	message_control->pitch = 0x25;
	message_control->roll = 0x35;
	message_control->yaw = 0x45;

	for(i = 0; i < 15; i++) {
		debug_printf("%d ", message[i]);
	}
	debug_printf("int: %d \n\r", sizeof(int));
 	*/


	a = fp(1.2345, 14);
	b = fp_mul(a, fp(2, 14));

	while (1) {
		if(runTimer(&parse_timer, 20)) {
			//check for new messages
			//printf("\n\r");
			if(protocol_parse_message()) {
				ResetTimer(&com_timeout_timer);
			}
			RunStateMachine();
			ResetTimer(&parse_timer);
		}

		if(runTimer(&debug_timer, 500)) {
			//printControlValues();
			//printEngineValues();

			debug_printf("fp = %d \n\r", a.n);
			debug_printf("dec 1 = %d \n\r", fp_frac(a.n, a.p) );

			fp_print(a, dstr);
			debug_printf("a = %s \n\r", dstr);

			fp_print(b, dstr);
			debug_printf("b = %s \n\r", dstr);

			/*if(protocol_log_requested()) {
				SensorLoggerSendLog();
				j = 50;
			}*/
			ResetTimer(&debug_timer);
		}

		if(runTimer(&com_timeout_timer, 500)) {
			PANIC();
		}

		delay(1);
	}

	DISABLE_INTERRUPT(INTERRUPT_GLOBAL);

	return 0;
}
