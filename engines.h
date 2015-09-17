#include "main.h"

#ifndef _ENGINES_H_GUARD
#define _ENGINES_H_GUARD

#define MAX_ENGINE_POWER 0x3FF
#define ENGINE_ADJUSTMENT 1

void _updateEngineValues(void);
void SetupEngines (void);
void SetEngineValues (unsigned short e1, unsigned short e2, unsigned short e3, unsigned short e4);
void EnginePANIC(void);
bool EnginesOff(void);
void printEngineValues(void);

typedef struct Engine{
	uint16_t setPoint;
	uint16_t currentValue;
}Engine;



#endif
