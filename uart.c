
#include <x32.h>
#include "uart.h"
#include "main.h"

/*------------------------------------------------------------------
 * uart_init -- init the uart for communication with the pc
 *------------------------------------------------------------------
 */
void uart_init() {
	//initialise variables
	char c;
	iptr = 0;
	optr = 0;

	// prepare rs232 rx interrupt and getchar handler
	SET_INTERRUPT_VECTOR(INTERRUPT_PRIMARY_RX, &isr_rs232_rx);
	SET_INTERRUPT_PRIORITY(INTERRUPT_PRIMARY_RX, 20);
	while (X32_rs232_char) c = X32_rs232_data; // empty buffer
	ENABLE_INTERRUPT(INTERRUPT_PRIMARY_RX);

	// prepare wireless rx interrupt and getchar handler
	/*SET_INTERRUPT_VECTOR(INTERRUPT_WIRELESS_RX, &isr_wireless_rx);
	SET_INTERRUPT_PRIORITY(INTERRUPT_WIRELESS_RX, 19);
	while (X32_wireless_char) c = X32_wireless_data; // empty buffer
	ENABLE_INTERRUPT(INTERRUPT_WIRELESS_RX);*/
}

/**
 * isr_rs232_rx -- rs232 rx interrupt handler, fires when byte is received
 *
 */
void isr_rs232_rx(void)
{
	int	c;

	// may have received > 1 char before IRQ is serviced so loop
	while (X32_rs232_char) {
		fifo[iptr++] = X32_rs232_data;
		if (iptr >= FIFOSIZE)
			iptr = 0;
	}

}

/**
 * isr_rs232_tx -- rs232 tx interrupt handler, fires when transmit is done
 *
 */
void isr_rs232_tx(void) {

}

/**
 * calculates the amount of bytes in the buffer
 */
int uart_buffer_size() {
	if(iptr >= optr) {
		return iptr-optr;
	} else {
		return FIFOSIZE - optr + iptr;
	}
}

/**
 * returns the char from the buffer with a certain offset
 */
char uart_get_char(int offset) {
	if(uart_buffer_size() > offset) {
		return fifo[optr+offset];
	}
	else {
		return 0;
	}
}

/**
 * Discards the first char from the buffer
 */
void uart_delete_char() {
	if(uart_buffer_size() > 0) {
		optr++;
	}
}
