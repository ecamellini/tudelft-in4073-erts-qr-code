#ifndef _ENGINES_H_GUARD
#define _ENGINES_H_GUARD

#define MAX_ENGINE_POWER 0x3FF
#define MAX_POWER_INCREASE 100
#define MAX_POWER_DECREASE 100

void SetupEngines (void);
void SetEngineValues (unsigned short e1, unsigned short e2, unsigned short e3, unsigned short e4);
void UpdateEngineValues (void);
typedef struct Engine{
	unsigned short EngineSetpoint;
	unsigned short EngineActual;
	short diff;
}Engine;

#endif
