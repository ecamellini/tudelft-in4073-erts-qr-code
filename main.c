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

	a = fp(1.2345, 14);
	//b = fp_div(a, fp(2, 5));
	b = fp_pow(a, 3);
	//todo test fp_pow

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

		if(runTimer(&debug_timer, 1500)) {
			//printControlValues();
			//printEngineValues();

			fp_print(a, dstr);
			debug_printf("a = %s \n\r", dstr);

			fp_print(b, dstr);
			debug_printf("b = %s \n\r", dstr);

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
