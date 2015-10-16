#include "debug.h"
#include "main.h"
#include "uart.h"
#include "protocol.h"
#include <stdio.h>


byte debug_buffer[DEBUG_BUFFER_SIZE] = {0};


static int _pc(int chr, void* param) {
	**(char**)param = (char)chr;
	*((char**)param) = *((char**)param)+1;
	return 1;
}

void message_printf(const char* fmt, ...) {
	//Message *message;
	va_list ap;
	int ret;
	void *vbuffer = (void*)debug_buffer;

	// start reading arguments
	va_start(ap, fmt);

	ret = _xprintf(_pc, (void*)&vbuffer, fmt, &ap);
	debug_buffer[ret] = '\0';

	// stop reading parameters
	va_end(ap);

	// send a message using the protocol
	//message = protocol_create_message(TYPE_DEBUG, ret, debug_buffer);
	#if DEBUG_MODE == DEBUG_MODE_DIRECT
		printf("%s\n\r", debug_buffer);
	#else
		if(uart_outbuffer_space() > 40) {
			protocol_send_new_message(TYPE_DEBUG, ret, debug_buffer);
		}
	#endif
}

