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
	LazyTimer debug_timer, com_timeout_timer;
	FixedPoint test, one, two;
	char dprint[10];

	uart_init();
	Engines_init();
	initTimer(&debug_timer);
	initTimer(&com_timeout_timer);

	j = 1;

	// start the fireworks
	ENABLE_INTERRUPT(INTERRUPT_GLOBAL);

	debug_printf("Communication established!\r\n");

	while(1){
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
			printControlValues();
			printEngineValues();

			pid_set_params(fp_from_int(1,14), fp_from_int(1,14), fp_from_int(1,14), fp_from_int(1,14));
			pid_yaw_control(400, 50, fp(0.1, 14), &test);
			/*one = fp(j,14);
			two = fp(0.1,14);
			test = fp_cons(0,14);

			fp_div_f((&test), (&one), (&two));*/
			fp_print(&test, dprint);
			debug_printf("test = %s", dprint);

			j += 5;

			ResetTimer(&debug_timer);
		}
	}

	DISABLE_INTERRUPT(INTERRUPT_GLOBAL);
	return 0;
}
