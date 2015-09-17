#ifndef _ENGINES_H_GUARD
#define _ENGINES_H_GUARD

#define MAX_ENGINE_POWER 0x3FF
#define ENGINE_ADJUSTMENT 2

#include "main.h"

void InitEngines (void);
void SetEngineValues (unsigned short e1, unsigned short e2, unsigned short e3, unsigned short e4);
void EnginePANIC(void);
bool EnginesOff(void);

typedef struct Engine{
	unsigned short EngineSetpoint;
	unsigned short real;
}Engine;



#endif
