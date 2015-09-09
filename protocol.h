#ifndef PROTOCOL_H
#define PROTOCOL_H

	#define START_BYTE_VALUE	0x4D //char 's'
	#define MIN_MESSAGE_SIZE	3
	#define START_BYTE			0
	//#define SEQUENCE_BYTE		1
	#define MESSAGE_TYPE_BYTE	1
	#define PAYLOAD_BYTE	2

	//define the size of the message types
	int MessageTypeSize[2] = {8, 4};


	typedef struct message_header {
		byte start_byte;
		//byte sequence_number;
		byte message_type;
		//byte *payload; //pointer to an allocated struct of one of the message types below
		byte checksum;
	} MessageHeader;

	/**
	 * Word union is defined in main.h, a word is a 2 byte value. The individual bytes are accessible using eg. lift.bytes.byte_msb
	 */
	typedef struct message_control {
		MessageHeader header;
		Word lift;
		Word roll;
		Word pitch;
		Word yaw;
	} MessageControl;

	typedef struct message_params {
		MessageHeader header;
		Word P0;
		Word P1;
		Word P2;
	} MessageParameters;

	bool protocol_check_message(void);
	byte* protocol_parse_message(void);

#endif

extern byte fifo[];
