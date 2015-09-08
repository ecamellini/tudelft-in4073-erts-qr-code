#include "logger.h"
#include <stdint.h>
#include <string.h>
#include <stdarg.h>

/* Page 58 of X32 user manual states:
--------------------------
	Note: malloc can only allocate blocks of memory within a user defined memory space. To
	use malloc, statically allocate a memory block with the name malloc_memory. In addition,
	an integer named malloc_memory_size is required which should hold the size of the memory
	block. The following code allocates 1KB for malloc to use:
	char malloc_memory[1024];
	malloc_memory_size = 1024;
-----------------------------
 	In the ES we are creating no other Dynamic allocation is sued, so its easier and more effecient
 	to just create a big statc block on the heap.
*/

LogEntry Log[LOG_ENTRY_SIZE];

union LoggingData loggingData;

uint16_t CurrentLogEntry = 0;
uint16_t CurrentDataEntry = 0;


int InitLogger(){
	return LogText("Logger Started");
}

int LogData(LogType msgType ,LogVar varType, uint8_t NumArgs, ...){
	va_list argp;
	va_start(argp, NumArgs);
	int i;

	if(LOG_ENTRY_SIZE == CurrentLogEntry){
		return OUT_OF_ENTRIES;
	}

	LogEntry * NewEntry = &Log[CurrentLogEntry];
	NewEntry->time = X32_US_CLOCK;
	NewEntry->msgType = msgType;
	NewEntry->varType = varType;
	NewEntry->numOfVars = NumArgs;
	NewEntry->dataLoc = CurrentDataEntry;


	for(i = 0; i < NumArgs; i++){
		if(CurrentDataEntry > LOG_DATA_SIZE - 4){
			va_end(argp);
			return OUT_OF_DATA;
		}

		switch(varType){
		case UINT8:
			loggingData.uint8[CurrentDataEntry] = (uint8_t) va_arg(argp,int);
			CurrentDataEntry++;
			break;
		case UINT16:
			loggingData.uint16[CurrentDataEntry/2] = (uint16_t) va_arg(argp,int);
			CurrentDataEntry += 2;
			break;
		case UINT32:
			loggingData.uint32[CurrentDataEntry/4] = (uint32_t) va_arg(argp,int);
			CurrentDataEntry += 4;
			break;
		case INT8:
			loggingData.int8[CurrentDataEntry] =  (int8_t) va_arg(argp,int);
			CurrentDataEntry++;
			break;
		case INT16:
			loggingData.int16[CurrentDataEntry/2] = (int16_t) va_arg(argp,int);
			CurrentDataEntry += 2;
			break;
		case INT32:
			loggingData.int32[CurrentDataEntry/4] = (int32_t) va_arg(argp,int);
			CurrentDataEntry += 4;
			break;

		default:
			va_end(argp);
			return (INVAILED_TYPE);
			break;
		}
	}
	if(CurrentDataEntry % 4 != 0){
		CurrentDataEntry+= 4 - (CurrentDataEntry%4);
	}

	CurrentLogEntry++;

	va_end(argp);
	return SUCCESS;
}

int LogText(const char * text){
	if(LOG_ENTRY_SIZE == CurrentLogEntry){
		return OUT_OF_ENTRIES;
	}

	if(CurrentDataEntry > LOG_DATA_SIZE - 16){
		return OUT_OF_DATA;
	}

	LogEntry * NewEntry = &Log[CurrentLogEntry];
	NewEntry->time = X32_US_CLOCK;
	NewEntry->msgType = TEXT;
	NewEntry->varType = INT8;
	NewEntry->numOfVars = strlen(text);
	NewEntry->dataLoc = CurrentDataEntry;
	memcpy(&loggingData.uint8[CurrentDataEntry],text,NewEntry->numOfVars);

	CurrentDataEntry += NewEntry->numOfVars;

	if(CurrentDataEntry % 4 != 0){ /*ensure DWORD Allingment*/
		CurrentDataEntry += 4 - (CurrentDataEntry%4);
	}

	CurrentLogEntry++;

	return SUCCESS;
}

#ifdef __linux__ /*for debugging purposes, wont be in the quadro copter*/
int main (void){
	InitLogger();
	LogData(JOYSTICK ,UINT16, 7, 1,2,3,4,5,6,7,8,9);
	InitLogger();
	return 0;
}
#endif




/*X32_US_CLOCK*/
