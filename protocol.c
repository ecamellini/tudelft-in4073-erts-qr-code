#include "main.h"
#include "uart.h"
#include "protocol.h"
#include "debug.h"
#include "statemachine.h"
#include "pidcontroller.h"
#include "EngineControl/EngineControl.h"
#include "Logger/SensorLogger.h"
#include <stdlib.h>
#include <stdio.h>

bool log_requested = 0; //global var is initialized by compiler to 0 EDIT: nope its not.

/**
 * Check the fifo buffer if it contains a valid message. Bytes before the start byte are discarded.
 */
bool _protocol_check_message() {
	char c, type;
	int message_size;

	if(uart_buffer_size() < 3) {
		return false;
	}

	//delete received bytes until START_BYTE is found, message always starts with a start byte
	c = uart_get_byte(START_BYTE);
	while (c != START_BYTE_VALUE) {
		//if buffer is empty, uart_delete_byte will return false
		if(!uart_delete_byte(1)) {
			break;
		}
		debug_printf("No start byte (0x%2x) \r\n", c);

		c = uart_get_byte(START_BYTE);
	}


	//check the size of the message
	type = uart_get_byte(MESSAGE_TYPE_BYTE);

	//check if type exists and is not zero
	if(type <= 0 || type > sizeof(MessageTypeSize)) {
		//if type not exists, remove bytes
		debug_printf("Wrong type (%d) \r\n", type);
		uart_delete_byte(MESSAGE_TYPE_BYTE);
		return false;
	}


	message_size = protocol_message_size(type);
	//debug_printf("payl: %d, mess: %d \r\n", message_size, uart_buffer_size());

	if(uart_buffer_size() >= MIN_MESSAGE_SIZE + message_size) {
		return true;
	}

	return false;
}


bool protocol_parse_message() {
	// init the variables,
	// create a pointer for each message type to which with malloc a pointer to memory can be initialised
	Message *message = malloc(sizeof(Message));
	MessageControl *message_control;
	MessageMode *message_mode;
	MessageParameters *message_params;
	byte *payloadptr, checksum;
	char c;
	int i, plength;
	bool checksum_right = false;

	//printf("before fetch:\r\n");
	//uart_print();

	//check if there could be a message
	if(!_protocol_check_message()) {
		free(message);
		return false;
	}

	//process the message further
	message->startbyte = uart_get_byte(START_BYTE);
	message->type = uart_get_byte(MESSAGE_TYPE_BYTE);

	//debug_printf("type: %d", message->type);

	plength = protocol_message_size(message->type);

	//create a new pointer to the message in a different variable with the desired type and fill the content
	switch(message->type) {
		case TYPE_CONTROL:
			payloadptr = malloc(sizeof(MessageControl));
			message_control = (MessageControl *)payloadptr;

			for(i = 0; i < sizeof(MessageControl); i++) {
				payloadptr[i] = uart_get_byte(PAYLOAD_BYTE+i);
			}

			//debug_printf("control: %d %d %d %d", message_control->lift, message_control->pitch, message_control->roll, message_control->yaw);

			message->payload = payloadptr;
			message->checksum = uart_get_byte(PAYLOAD_BYTE+8);

			checksum = protocol_calc_checksum(TYPE_CONTROL, message->payload, plength);
			if(message->checksum == checksum) {
				//call other modules function
				SetControls(message_control->roll, message_control->pitch, message_control->yaw, message_control->lift);
				checksum_right = true;
			} else {
				//message is discarded
				//debug_printf("checksum rec: %d calc: %d", message->checksum, checksum);
			}

			break;
		case TYPE_MODE:
			payloadptr = malloc(sizeof(MessageMode));
			message_mode = (MessageMode *)payloadptr;
			message_mode->mode = uart_get_byte(PAYLOAD_BYTE);

			message->payload = payloadptr;
			message->checksum = uart_get_byte(PAYLOAD_BYTE+1);

			//debug_printf("Mode msg received: %d", message_mode->mode);

			checksum = protocol_calc_checksum(TYPE_MODE, message->payload, plength);
			if(message->checksum == checksum) {
				//call other modules function
				setState(message_mode->mode);
				protocol_ack(TYPE_MODE);
				checksum_right = true;
			} else {
				//message is discarded
				//debug_printf("checksum rec: %d calc: %d", message->checksum, checksum);
			}

			break;

		case TYPE_ALGO_PARAMS:
			payloadptr = malloc(sizeof(MessageParameters));
			message_params = (MessageParameters *)payloadptr;

			for(i = 0; i < sizeof(MessageParameters); i++) {
				payloadptr[i] = uart_get_byte(PAYLOAD_BYTE+i);
			}

			message->payload = payloadptr;
			message->checksum = uart_get_byte(PAYLOAD_BYTE+6);

			checksum = protocol_calc_checksum(TYPE_ALGO_PARAMS, message->payload, plength);
			if(message->checksum == checksum) {
				//call other modules function
				protocol_ack(TYPE_ALGO_PARAMS);
				debug_printf("algo p: %d %d %d", message_params->P0, message_params->P1, message_params->P2);
				pid_set_params(message_params->P0, message_params->P1, message_params->P2);
				checksum_right = true;
			} else {
				//message is discarded
				//debug_printf("checksum rec: %d calc: %d", message->checksum, checksum);
			}

			break;

		case TYPE_LOG_START:
			if(uart_checksum(MESSAGE_TYPE_BYTE, 1)) {
				//checksum is right, so call log module function to start logging
				checksum_right = true;
				protocol_ack(TYPE_LOG_START);
				//free(message);

				SensorLoggerStart();
			}
			break;

		case TYPE_LOG_REQUEST:
			if(uart_checksum(MESSAGE_TYPE_BYTE, 1)) {
				//checksum is right, so call log module function to start sending log
				debug_printf("a log is now requested");
				checksum_right = true;
				log_requested = true;
				protocol_ack(TYPE_LOG_REQUEST);
			}
			break;

		case TYPE_LOG_SENSORS:
		case TYPE_LOG_TELEMETRY:
		case TYPE_DEBUG:
		case TYPE_TELEMTERY:
		case TYPE_ACK:
		default:
			//only send by fpga and receivemente implemented on pc
			free(message);
			return false;
			break;
	}

	//remove this message from the buffer: start byte (1), message type (1), payload (~) and checksum (1)

	uart_delete_byte(PAYLOAD_BYTE + protocol_message_size(message->type) + 1);
	//printf("after fetch:\n\r");
	//uart_print();

	free(message);
	free(payloadptr);

	return checksum_right;
}

int protocol_calc_checksum(int type, byte* payload, int length) {
	//init vars, also sum type
	byte sum = type;
	int i;

	// access the message struct like an array, byte by byte
	for(i = 0; i < length; i++) {
		//sum the bytes, because we use a byte as type, it will overflow many times, which is what we need
		sum += payload[i];
	}

	return sum;
}

Message* protocol_create_message(byte message_type, int plength, void *payload) {
	byte* messageptr = malloc(sizeof(Message));
	Message* message = (Message *)messageptr;
	int i, mlength;

	message->type = message_type;
	mlength = protocol_message_size(message->type);

	if(plength > mlength) {
		plength = mlength;
	}

	message->payload = payload;
	return message;
}

/**
 * Send a message, calculates the checksum from the type and payload
 */
void protocol_send_fixed_message(byte type, int payload_size, ...) {
	int i;
	byte b;
	byte checksum = type;
	va_list ap;

	uart_send_byte(START_BYTE_VALUE);
	uart_send_byte(type);

	va_start(ap, payload_size);
	for(i = 0; i < payload_size; i++) {
		b = va_arg(ap, byte);
		checksum += b;
		uart_send_byte(b);
	}

	uart_send_byte(checksum);

	va_end(ap);
}

void protocol_send_message(Message *message, int plength) {
	int i, mlength;
	byte checksum;

	//check type and message/payload length
	mlength = protocol_message_size(message->type);
	if(mlength == 0) {
		debug_printf("error");
		return;
	}

	//if payload size is larger than max message size, cut of the message
	if(plength > mlength) {
		plength = mlength;
	}

	//calculate the checksum
	message->checksum = protocol_calc_checksum(message->type, message->payload, plength);

	//send the message
	uart_send_byte(START_BYTE_VALUE);
	uart_send_byte(message->type);

	//send the payload
	for(i = 0; i < plength; i++) {
		uart_send_byte(message->payload[i]);
	}

	//send 0-bytes if the payload is shorter than message size
	for(; i < mlength; i++) {
		uart_send_byte(0);
	}

	//send the checksum
	uart_send_byte(message->checksum);

	//free the memory
	free(message);
}

/**
 * Shorthand for protocol_send_message(protocol_create_message(...), ...);
 */
void protocol_send_new_message(byte message_type, int plength, void *payload) {
	protocol_send_message(protocol_create_message(message_type, plength, payload), plength);
}

void protocol_ack(char type) {
	//send the acknowledgment
	uart_send_byte(START_BYTE_VALUE);
	uart_send_byte(TYPE_ACK);
	uart_send_byte(type);
	uart_send_byte((uint8_t)(TYPE_ACK + type));

}

int protocol_message_size(int type) {
	if((type > 0) && (type <= sizeof(MessageTypeSize))) {
		return MessageTypeSize[type-1];
	}
	return 0;
}

bool protocol_log_requested() {
	return log_requested;
}

void protocol_log_send(void){
	log_requested = false;
}
