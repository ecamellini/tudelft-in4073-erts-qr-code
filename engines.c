#include "engines.h"

Engine e1, e2, e3, e4;

void SetupEngines (void){
	e1.EngineActual = 0;
	e1.EngineSetpoint = 0;
	e1.diff = 0;

	e2.EngineActual = 0;
	e2.EngineSetpoint = 0;
	e2.diff = 0;

	e3.EngineActual = 0;
	e3.EngineSetpoint = 0;
	e3.diff = 0;

	e4.EngineActual = 0;
	e4.EngineSetpoint = 0;
	e4.diff = 0;
}

/*this fucntions should be used to set new engine vaules*/
void SetEngineValues (unsigned short p1, unsigned short p2, unsigned short p3, unsigned short p4){
	if(p1 < MAX_ENGINE_POWER){
		e1.EngineSetpoint = p1;
	}
	else{
		e1.EngineSetpoint = MAX_ENGINE_POWER;
	}

	if(p2 < MAX_ENGINE_POWER){
		e1.EngineSetpoint = p2;
	}
	else{
		e2.EngineSetpoint = MAX_ENGINE_POWER;
	}

	if(p3 < MAX_ENGINE_POWER){
		e3.EngineSetpoint = p3;
	}
	else{
		e3.EngineSetpoint = MAX_ENGINE_POWER;
	}

	if(p1 < MAX_ENGINE_POWER){
		e4.EngineSetpoint = p4;
	}
	else{
		e4.EngineSetpoint = MAX_ENGINE_POWER;
	}

    e1.diff = e1.EngineSetpoint - e1.EngineActual;
    e2.diff = e2.EngineSetpoint - e2.EngineActual;
    e3.diff = e3.EngineSetpoint - e3.EngineActual;
    e4.diff = e4.EngineSetpoint - e4.EngineActual;
}

/*should be called at a set rate by state machine*/
void UpdateEngineValues (void){
	short diff;

	diff = e1.EngineSetpoint - e1.EngineActual;

	if(diff > MAX_POWER_INCREASE){
		e1.EngineActual += MAX_POWER_INCREASE;
	}
	else
	{
		if(diff < MAX_POWER_DECREASE){
			e1.EngineActual -= MAX_POWER_DECREASE;
		}
		else
		{
			e1.EngineActual += diff;
		}
	}

	diff = e2.EngineSetpoint - e2.EngineActual;

	if(diff > MAX_POWER_INCREASE){
		e2.EngineActual += MAX_POWER_INCREASE;
	}
	else
	{
		if(diff < MAX_POWER_DECREASE){
			e2.EngineActual -= MAX_POWER_DECREASE;
		}
		else
		{
			e2.EngineActual += diff;
		}
	}
}
