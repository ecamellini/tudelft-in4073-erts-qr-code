#ifndef PROTOCOL_H
#define PROTOCOL_H

	#define START_BYTE_VALUE	0x4D
	#define MIN_MESSAGE_SIZE	3
	#define START_BYTE			0
	#define MESSAGE_TYPE_BYTE	1
	#define PAYLOAD_BYTE		2

	#define TYPE_CONTROL		1
	#define TYPE_MODE			2
	#define TYPE_ALGO_PARAMS	3
	#define TYPE_DEBUG			4
	#define TYPE_TELEMTERY		5
	#define TYPE_LOG			6
	#define TYPE_ACK			7

	//define the size of the message types
	byte MessageTypeSize[6] = {8, 1, 6, 30, 4, 100};

	typedef struct message {
		byte startbyte;
		byte type;
		byte checksum;
		byte* payload;
	} Message;

	typedef struct message_header {
		byte start_byte;
		uint16_t message_type; //because of alignment, this field is 16bit so the struct fills one 32bit value
		byte checksum;
	} MessageHeader;

	/**
	 * Word union is defined in main.h, a word is a 2 byte value. The individual bytes are accessible using eg. lift.bytes.byte_msb
	 */
	typedef struct message_control {
		uint16_t lift;
		uint16_t roll;
		uint16_t pitch;
		uint16_t yaw;
	} MessageControl;

	typedef struct message_mode {
		uint8_t mode;
	} MessageMode;


	typedef struct message_params {
		uint16_t P0;
		uint16_t P1;
		uint16_t P2;
	} MessageParameters;

	typedef struct message_debug {
		MessageHeader header;
		char debugstr[30];
	} MessageDebug;

	bool protocol_check_message(void);
	bool protocol_parse_message(void);
	void protocol_send_fixed_message(byte, int, ...);
	Message* protocol_create_message(byte, int, void*);
	void protocol_send_message(Message*, int);
	void protocol_send_new_message(byte, int, void*);
	void protocol_ack(char);
	bool protocol_buffer_empty();
	int protocol_message_size(int);

#endif

extern byte fifo[];
