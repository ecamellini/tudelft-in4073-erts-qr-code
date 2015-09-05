#define START_BYTE_VALUE	0x4D
#define MIN_MESSAGE_SIZE	5
#define START_BYTE			0
#define SEQUENCE_BYTE		1
#define MESSAGE_TYPE_BYTE	3


typedef enum {
	MessageControl,
	MessageType2
} MessageType;

//define the size of the message types
int MessageTypeSize[2] = {8, 4};


typedef struct message {
	byte start_byte;
	byte sequence_number;
	byte message_type;
	byte *payload; //pointer to an allocated struct of one of the message types below
	byte checksum;
} Message;

/**
 * Word union is defined in main.h, a word is a 2 byte value. The individual bytes are accessible using lift.
 */
typedef struct message_control {
	Word lift;
	Word roll;
	Word pitch;
	Word yaw;
} MessageControl;

extern char fifo[];
