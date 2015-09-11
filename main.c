/*------------------------------------------------------------------
 *  main.c
 *------------------------------------------------------------------
 */


#include "main.h"
#include "uart.h"
#include "protocol.h"
#include "timer.h"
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

	uart_init();

	// start the fireworks
	ENABLE_INTERRUPT(INTERRUPT_GLOBAL);

	printf("Communication established!\r\n");

	//todo implement sending real time data to computer
	//todo implement manual mode controller which uses data from messages
	//todo empty messages from buffer after parsing
	//todo free message alloc after using
	//todo maybe another way to calc checksum
	//todo make one function to check/parse messages

	wait_init(TIMER_1, 100);
	wait_init(TIMER_2, 5000);
	wait_init(TIMER_3, 1000);

	while (1) {
		if(wait_passed(TIMER_1)) {
			//check for new messages
			protocol_parse_message();
			wait_init(TIMER_1, 1000);
		}

		if(wait_passed(TIMER_2)) {
			uart_print();
			wait_init(TIMER_2, 2000);
		}

		if(wait_passed(TIMER_3)) {
			uart_send_byte(4 + '0');
			for(i = 0; i < 10; i++) {
				uart_send_byte(i + '0');
			}
			wait_init(TIMER_3, 1000);
		}


		delay(1);
	}

	DISABLE_INTERRUPT(INTERRUPT_GLOBAL);

	return 0;
}
