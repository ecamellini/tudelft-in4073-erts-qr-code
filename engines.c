#include "engines.h"
#include "main.h"
#include "debug.h"
#include "x32.h"

Engine e1, e2, e3, e4;
static int EngineAdjustment = ENGINE_ADJUSTMENT;

void SetEngineAdjustement (int newVal){
	EngineAdjustment = newVal;
}

void isr_timer(void)
{
        (X32_QR_a0 > e1.EngineSetpoint) ? (X32_QR_a0 -= EngineAdjustment) : (X32_QR_a0 += EngineAdjustment);
        (X32_QR_a1 > e2.EngineSetpoint) ? (X32_QR_a1 -= EngineAdjustment) : (X32_QR_a1 += EngineAdjustment);
        (X32_QR_a2 > e3.EngineSetpoint) ? (X32_QR_a2 -= EngineAdjustment) : (X32_QR_a2 += EngineAdjustment);
        (X32_QR_a3 > e4.EngineSetpoint) ? (X32_QR_a3 -= EngineAdjustment) : (X32_QR_a3 += EngineAdjustment);
}

void isr_panic_timer(void)
{
	(X32_QR_a0 != 0) ? (X32_QR_a0--) : (X32_QR_a0 = 0);
	(X32_QR_a1 != 0) ? (X32_QR_a1--) : (X32_QR_a1 = 0);
	(X32_QR_a2 != 0) ? (X32_QR_a2--) : (X32_QR_a2 = 0);
	(X32_QR_a3 != 0) ? (X32_QR_a3--) : (X32_QR_a3 = 0);

}

void SetupEngines(){
	e1.EngineSetpoint = 0;
	e2.EngineSetpoint = 0;
	e3.EngineSetpoint = 0;
	e4.EngineSetpoint = 0;

	/*Copy pasted from example*/
    X32_timer_per = 2 * CLOCKS_PER_MS;
    SET_INTERRUPT_VECTOR(INTERRUPT_TIMER1, &isr_timer);
    SET_INTERRUPT_PRIORITY(INTERRUPT_TIMER1, 22);
    ENABLE_INTERRUPT(INTERRUPT_TIMER1);
}

void EnginePANIC(void){
    DISABLE_INTERRUPT(INTERRUPT_TIMER1);
    X32_timer_per = 2 * CLOCKS_PER_MS;
    SET_INTERRUPT_VECTOR(INTERRUPT_TIMER1, &isr_panic_timer);
    ENABLE_INTERRUPT(INTERRUPT_TIMER1);

	SetEngineValues (0,0,0,0);
}

/**
 * this fucntions should be used to set new engine vaules
 */
void SetEngineValues (unsigned short p1, unsigned short p2, unsigned short p3, unsigned short p4){
	/*clip values at maximum and assing*/
	(p1 < MAX_ENGINE_POWER) ? (e1.EngineSetpoint = p1) : (e1.EngineSetpoint = MAX_ENGINE_POWER);
	(p2 < MAX_ENGINE_POWER) ? (e2.EngineSetpoint = p2) : (e2.EngineSetpoint = MAX_ENGINE_POWER);
	(p3 < MAX_ENGINE_POWER) ? (e3.EngineSetpoint = p3) : (e3.EngineSetpoint = MAX_ENGINE_POWER);
	(p4 < MAX_ENGINE_POWER) ? (e4.EngineSetpoint = p4) : (e4.EngineSetpoint = MAX_ENGINE_POWER);
}


bool EnginesOff(void){
	if(X32_QR_a0 || X32_QR_a0 || X32_QR_a0 || X32_QR_a0){
		return false;
	}
	return true;
}

void printEngineValues() {
	debug_printf("Engines: %d %d %d %d \n\r", X32_QR_a0, X32_QR_a1, X32_QR_a2, X32_QR_a3);
}
