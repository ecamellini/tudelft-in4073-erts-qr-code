#include "main.h"
#include "uart.h"
#include "protocol.h"
#include <stdlib.h>
#include <stdio.h>

/**
 * Check the fifo buffer if it contains a valid message. Bytes before the start byte are discarded.
 */
bool protocol_check_message() {
	char c, type;
	int message_size;

	//delete received bytes until START_BYTE is found, message always starts with a start byte
	c = uart_get_byte(START_BYTE);
	while (c != START_BYTE_VALUE) {
		if(uart_buffer_size() <= 0) {
			return false;
		}
		uart_delete_byte();
		printf("No start byte (0x%2x) \r\n", c);

		c = uart_get_byte(START_BYTE);
	}


	//check the size of the message
	type = uart_get_byte(MESSAGE_TYPE_BYTE);

	//check if type exists and is not zero
	if(type <= 0 && type > sizeof(MessageTypeSize)) {
		return false;
	}

	message_size = MessageTypeSize[type-1];
	printf("payl: %d, mess: %d \r\n", message_size, uart_buffer_size());

	if(uart_buffer_size() >= MIN_MESSAGE_SIZE + message_size) {
		return true;
	}

	return false;
}


byte* protocol_parse_message() {
	// init the variables,
	// create a pointer for each message type to which with malloc a pointer to memory can be initialised
	MessageHeader message_header;
	MessageControl *message_control;
	MessageParameters *message_params;
	byte *message, checksum;
	char c;

	//check if there could be a message
	if(!protocol_check_message()) {
		return 0;
	}

	//process the message further
	message_header.start_byte = uart_get_byte(START_BYTE);
	message_header.message_type = uart_get_byte(MESSAGE_TYPE_BYTE);

	//create a new pointer to the message in a different variable with the desired type and fill the content
	switch(message_header.message_type) {
		case 0x01:
			message = malloc(sizeof(MessageControl));
			message_control = (MessageControl *)message;

			message_control->header = message_header;
			message_control->lift.bytes[0] = uart_get_byte(PAYLOAD_BYTE);
			message_control->lift.bytes[1] = uart_get_byte(PAYLOAD_BYTE+1);
			message_control->pitch.bytes[0] = uart_get_byte(PAYLOAD_BYTE+2);
			message_control->pitch.bytes[1] = uart_get_byte(PAYLOAD_BYTE+3);
			message_control->roll.bytes[0] = uart_get_byte(PAYLOAD_BYTE+4);
			message_control->roll.bytes[1] = uart_get_byte(PAYLOAD_BYTE+5);
			message_control->yaw.bytes[0] = uart_get_byte(PAYLOAD_BYTE+6);
			message_control->yaw.bytes[1] = uart_get_byte(PAYLOAD_BYTE+7);

			message_control->header.checksum = uart_get_byte(PAYLOAD_BYTE+8);

			checksum = uart_checksum(MESSAGE_TYPE_BYTE, 1+MessageTypeSize[message_header.message_type-1]);

			if(message_control->header.checksum == checksum) {
				//printf();
			} else {
				printf("checksum rec: %d calc: %d", message_control->header.checksum, checksum);
			}
			break;
		case 0x02:
			//*message = malloc(sizeof(MessageParameters));
			message_params = (MessageParameters *)message;

			message_params->header = message_header;
			break;
	}


	return message;
}

int protocol_calc_checksum(byte *message, int length) {
	byte sum = 0;
	int i = 0;

	//access the message struct like an array, byte by byte
	for(; i < length; i++) {
		//sum the bytes, because we use a byte as type, it will overflow many times, which is what we need
		sum += message[i];
	}

	return sum;
}

void protocol_fill_message() {

}

void protocol_send_realtimeinfo() {
	MessageControl message;
	MessageHeader header;
	header.message_type = 1;
	message.header = header;
	message.lift.w = 30;
	message.pitch.w = 60;
	message.roll.w = 90;
	message.yaw.w = 2;
	header.checksum = (byte) header.message_type
							+ message.lift.bytes[0] + message.lift.bytes[1]
							+ message.pitch.bytes[0] + message.pitch.bytes[1]
			                + message.roll.bytes[0] + message.roll.bytes[1]
							+ message.yaw.bytes[0] + message.yaw.bytes[1];


}

