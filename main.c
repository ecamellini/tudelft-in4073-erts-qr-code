#include "main.h"
#include "statemachine.h"
#include "engines.h"
#include "EngineControl/EngineControl.h"
#include "LazyTimer/LazyTimer.h"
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
	int i;
	byte *message;
	MessageControl *message_control;
	struct teststr *test;
	LazyTimer message_timer;

	uart_init();
	Engines_init();
	initTimer(&message_timer);

	// start the fireworks
	ENABLE_INTERRUPT(INTERRUPT_GLOBAL);

	debug_printf("Communication established!\r\n");

	//todo implement sending real time telemetry data to computer (control response time, etc. see ass p. 5) -> should be implemented in e.g. engine controller
	//todo measure timeout

	wait_init(TIMER_1, 10);
	wait_init(TIMER_2, 0);
	wait_init(TIMER_3, 500);

	message = malloc(sizeof(MessageControl));
	message_control = (MessageControl *)message;

	message_control->lift = 0x15;
	message_control->pitch = 0x25;
	message_control->roll = 0x35;
	message_control->yaw = 0x45;

	for(i = 0; i < 15; i++) {
		debug_printf("%d ", message[i]);
	}
	debug_printf("typesize: %d \n\r", sizeof(message_control));

	while (1) {
		if(wait_passed(TIMER_1)) {
			//check for new messages
			//printf("\n\r");
			if(protocol_parse_message()) {
				ResetTimer(&message_timer);
				RunStateMachine();
			}
			wait_init(TIMER_1, 20);
		}

		if(wait_passed(TIMER_2)) {
			RunStateMachine();
			wait_init(TIMER_2, 100);
		}

		if(wait_passed(TIMER_3)) {
			printControlValues();
			printEngineValues();
			//protocol_send_new_message(TYPE_CONTROL, sizeof(MessageControl), (void *)message_control);
			wait_init(TIMER_3, 1500);
		}

		if(runTimer(&message_timer, 500)) {
			PANIC();
		}

		delay(1);
	}

	DISABLE_INTERRUPT(INTERRUPT_GLOBAL);

	return 0;
}
