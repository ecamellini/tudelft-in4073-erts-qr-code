#include <stdint.h>

#define LOG_ENTRY_SIZE 1024 	/* LOG_DATA_SIZE * 10 = bytes of mem used for entry*/
#define LOG_DATA_SIZE 16384		/* size of memory allocated for holding logged data in bytes. 16384 means 16 bytes per entry*/

/*logger error codes*/
#define SUCCESS 0;
#define OUT_OF_ENTRIES 1
#define OUT_OF_DATA 2
#define INVAILED_TYPE 3

#define X32_US_CLOCK 1 /*this is a stub*/

typedef enum {TEXT, JOYSTICK, ENGINE, SENSOR} LogType;
typedef enum {UINT8, UINT16, UINT32, INT8, INT16, INT32, CHAR} LogVar;

union LoggingData{
	uint8_t uint8[LOG_DATA_SIZE];
	uint16_t uint16[LOG_DATA_SIZE/2];
	uint32_t uint32[LOG_DATA_SIZE/4];
	int8_t int8[LOG_DATA_SIZE];
	int16_t int16[LOG_DATA_SIZE/2];
	int32_t int32[LOG_DATA_SIZE/4];
};

/*log entry 10 byte*/
typedef struct LogEntry{
	uint32_t time;
	LogType msgType;
	LogVar varType;
	uint8_t numOfVars;
	uint16_t dataLoc;
} LogEntry;


int LogData(LogType msgType ,LogVar varType, uint8_t NumArgs, ...);
int LogText(const char * text);
