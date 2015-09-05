#include "main.h"
#include "uart.h"
#include "protocol.h"

/**
 * Check the fifo buffer if it contains a valid message. Bytes before the start byte are discarded.
 */
bool protocol_check_message() {
	char c;

	//delete received bytes until START_BYTE is found, message always starts with a start byte
	while (uart_get_char(START_BYTE) != START_BYTE_VALUE) {
		uart_delete_char();
	}

	//check if it can be a complete message at all
	if(uart_buffer_size() < MIN_MESSAGE_SIZE) {
		return false;
	}

	//check the size of the message
	//ToDo check if this assignment works
	MessageType type = uart_get_char(MESSAGE_TYPE_BYTE);
	int message_size = MessageTypeSize[type];

	printf("mess type: %d", type);

	if(uart_buffer_size() > MIN_MESSAGE_SIZE + message_size) {
		return true;
	}

	return false;
}


void protocol_parse_message() {

}
