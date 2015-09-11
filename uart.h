#include "main.h"

#ifndef UART_H
#define UART_H

	// RX FIFO
	#define BUFFERSIZE 30
	byte	fifo[BUFFERSIZE];
	int		iptr, optr;

	byte 	sndbuf[BUFFERSIZE];
	int		isndptr, osndptr;
	bool 	sndready;

	// define the functions
	void uart_init(void);
	void isr_rs232_rx(void);
	void isr_rs232_tx(void);
	void uart_delete_byte(void);
	void uart_print(void);
	int uart_checksum(int, int);
	void uart_send_byte(byte);
	void uart_putchar();

#endif
