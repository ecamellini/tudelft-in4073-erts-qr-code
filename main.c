/*------------------------------------------------------------------
 *  main.c
 *------------------------------------------------------------------
 */


#include "main.h"
#include "uart.h"
#include "protocol.h"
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

	while (1) {
		if(protocol_check_message()) {
			protocol_parse_message();
		}
		/*c = uart_get_byte(0);
		if(c != -1) {
			uart_delete_byte();
			printf("%c", c);
		}*/
		uart_print();

		delay(1000);
	}

	DISABLE_INTERRUPT(INTERRUPT_GLOBAL);

	return 0;
}

/**
 * delay -- busy-wait for ms milliseconds
 *
 */
void delay(int ms)
{
	int time = X32_ms_clock;
	while(X32_ms_clock - time < ms);
}
