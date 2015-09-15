#ifndef _ENGINES_H_GUARD
#define _ENGINES_H_GUARD

#define MAX_ENGINE_POWER 0x3FF
#define ENGINE_ADJUSTMENT 1

#include "main.h"

void SetupEngines (void);
void SetEngineValues (unsigned short e1, unsigned short e2, unsigned short e3, unsigned short e4);
void EnginePANIC(void);
bool EnginesOff(void);

typedef struct Engine{
	unsigned short EngineSetpoint;
}Engine;



#endif
