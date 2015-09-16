/*------------------------------------------------------------------
 *  main.c
 *------------------------------------------------------------------
 */


#include "main.h"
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

	uart_init();

	// start the fireworks
	ENABLE_INTERRUPT(INTERRUPT_GLOBAL);

	debug_printf("Communication established!\r\n");

	//todo implement sending real time telemetry data to computer (control response time, etc. see ass p. 5)
	//todo measure timeout
	//todo empty messages from buffer after parsing
	//todo free message alloc after using
	//todo make one function to check/parse messages
	//todo ack important messages (define on wiki)

	wait_init(TIMER_1, 10);
	wait_init(TIMER_2, 5000);
	wait_init(TIMER_3, 5000);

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
			protocol_parse_message();
			wait_init(TIMER_1, 20);
		}

		if(wait_passed(TIMER_2)) {
			uart_print();
			wait_init(TIMER_2, 1000);
		}

		if(wait_passed(TIMER_3)) {
			//protocol_send_message(protocol_create_message(TYPE_CONTROL, sizeof(MessageControl), (void *)message_control), sizeof(MessageControl));
			wait_init(TIMER_3, 500);
		}

		delay(1);
	}

	DISABLE_INTERRUPT(INTERRUPT_GLOBAL);

	return 0;
}
