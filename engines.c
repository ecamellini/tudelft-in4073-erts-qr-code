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
        //(e1.currentValue > e1.setPoint) ? (e1.currentValue -= EngineAdjustment) : (e1.currentValue += EngineAdjustment);
        //(e2.currentValue > e2.setPoint) ? (e2.currentValue -= EngineAdjustment) : (e2.currentValue += EngineAdjustment);
        //(e3.currentValue > e3.setPoint) ? (e3.currentValue -= EngineAdjustment) : (e3.currentValue += EngineAdjustment);
        //(e4.currentValue > e4.setPoint) ? (e4.currentValue -= EngineAdjustment) : (e4.currentValue += EngineAdjustment);

		// this way it's also possible to keep engines at 0 (needed for enginesOff())
        if(e1.currentValue > e1.setPoint) {
        	e1.currentValue -= EngineAdjustment;
        } else if(e1.currentValue < e1.setPoint) {
        	e1.currentValue += EngineAdjustment;
        }

        if(e2.currentValue > e2.setPoint) {
			e2.currentValue -= EngineAdjustment;
		} else if(e2.currentValue < e2.setPoint) {
			e2.currentValue += EngineAdjustment;
		}

        if(e3.currentValue > e3.setPoint) {
			e3.currentValue -= EngineAdjustment;
		} else if(e3.currentValue < e3.setPoint) {
			e3.currentValue += EngineAdjustment;
		}

        if(e4.currentValue > e4.setPoint) {
			e4.currentValue -= EngineAdjustment;
		} else if(e4.currentValue < e4.setPoint) {
			e4.currentValue += EngineAdjustment;
		}

        _updateEngineValues();
}

void isr_panic_timer(void)
{
	(e1.currentValue != 0) ? (e1.currentValue--) : (e1.currentValue = 0);
	(e2.currentValue != 0) ? (e2.currentValue--) : (e2.currentValue = 0);
	(e3.currentValue != 0) ? (e3.currentValue--) : (e3.currentValue = 0);
	(e4.currentValue != 0) ? (e4.currentValue--) : (e4.currentValue = 0);

	_updateEngineValues();
}

/**
 * function should only be called from within this file
 * copies the current values to the engine registers.
 */
void _updateEngineValues() {
	X32_QR_a0 = e1.currentValue;
	X32_QR_a1 = e2.currentValue;
	X32_QR_a2 = e3.currentValue;
	X32_QR_a3 = e4.currentValue;
}

void SetupEngines(){
	e1.setPoint = 0;
	e2.setPoint = 0;
	e3.setPoint = 0;
	e4.setPoint = 0;

	e1.currentValue = 0;
	e2.currentValue = 0;
	e3.currentValue = 0;
	e4.currentValue = 0;

	/*Copy pasted from example*/
    X32_timer_per = 2 * CLOCKS_PER_MS;
    SET_INTERRUPT_VECTOR(INTERRUPT_TIMER1, &isr_timer);
    SET_INTERRUPT_PRIORITY(INTERRUPT_TIMER1, 22);
    ENABLE_INTERRUPT(INTERRUPT_TIMER1);

    _updateEngineValues();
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
void SetEngineValues(unsigned short p1, unsigned short p2, unsigned short p3, unsigned short p4){
	/*clip values at maximum and assing*/
	(p1 < MAX_ENGINE_POWER) ? (e1.setPoint = p1) : (e1.setPoint = MAX_ENGINE_POWER);
	(p2 < MAX_ENGINE_POWER) ? (e2.setPoint = p2) : (e2.setPoint = MAX_ENGINE_POWER);
	(p3 < MAX_ENGINE_POWER) ? (e3.setPoint = p3) : (e3.setPoint = MAX_ENGINE_POWER);
	(p4 < MAX_ENGINE_POWER) ? (e4.setPoint = p4) : (e4.setPoint = MAX_ENGINE_POWER);
}


bool EnginesOff(void){
	if(e1.currentValue || e2.currentValue || e3.currentValue || e4.currentValue){
		return false;
	}
	return true;
}

void printEngineValues() {
	debug_printf("Engines: %d %d %d %d (%d) \n\r", e1.currentValue, e2.currentValue, e3.currentValue, e4.currentValue, EnginesOff());
}
