#include "main.h"

#ifndef UART_H
#define UART_H

	// RX FIFO
	#define FIFOSIZE 30
	byte	fifo[FIFOSIZE];
	int		iptr, optr;

	// define the functions
	void uart_init(void);
	void isr_rs232_rx(void);
	void isr_rs232_tx(void);
	void uart_delete_byte(void);
	void uart_print(void);
	int uart_checksum(int, int);

#endif
