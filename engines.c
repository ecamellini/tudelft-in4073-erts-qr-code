#include "main.h"
#include "engines.h"
#include "x32.h"
#include "Logger/SensorLogger.h"
#include "debug.h"
#include "filter.h"

Engine e1, e2, e3, e4;
static int EngineAdjustment = ENGINE_ADJUSTMENT;

void SetEngineAdjustement (int newVal){
	EngineAdjustment = newVal;
}

void isr_timer(void)
{
		static unsigned int i = 0;
		//commented part is faster, but uncomented one is garanteed to work.*/
		//(e1.real > e1.EngineSetpoint) ? (e1.real -= EngineAdjustment) : (e1.real += EngineAdjustment);
		//(e2.real > e2.EngineSetpoint) ? (e2.real -= EngineAdjustment) : (e2.real += EngineAdjustment);
		//(e3.real > e3.EngineSetpoint) ? (e3.real -= EngineAdjustment) : (e3.real += EngineAdjustment);
		//(e4.real > e4.EngineSetpoint) ? (e4.real -= EngineAdjustment) : (e4.real += EngineAdjustment);

		// this way it's also possible to keep engines at 0 (needed for enginesOff())
        if(e1.real > e1.EngineSetpoint) {
        	e1.real -= EngineAdjustment;
        } else if(e1.real < e1.EngineSetpoint) {
        	e1.real += EngineAdjustment;
        }

        if(e2.real > e2.EngineSetpoint) {
			e2.real -= EngineAdjustment;
		} else if(e2.real < e2.EngineSetpoint) {
			e2.real += EngineAdjustment;
		}

        if(e3.real > e3.EngineSetpoint) {
			e3.real -= EngineAdjustment;
		} else if(e3.real < e3.EngineSetpoint) {
			e3.real += EngineAdjustment;
		}

        if(e4.real > e4.EngineSetpoint) {
			e4.real -= EngineAdjustment;
		} else if(e4.real < e4.EngineSetpoint) {
			e4.real += EngineAdjustment;
		}

    	X32_QR_a0 = e1.real;
    	X32_QR_a1 = e2.real;
    	X32_QR_a2 = e3.real;
    	X32_QR_a3 = e4.real;

    	sensors[0][SensorWriteIndex] = X32_QR_s0;
    	sensors[1][SensorWriteIndex] = X32_QR_s1;
    	sensors[2][SensorWriteIndex] = X32_QR_s2;
    	sensors[3][SensorWriteIndex] = X32_QR_s3;
    	sensors[4][SensorWriteIndex] = X32_QR_s4;
    	sensors[5][SensorWriteIndex] = X32_QR_s5;
			timestamps[SensorWriteIndex] = X32_us_clock;

    	SensorWriteIndex++;
    	if(SensorWriteIndex == 100){
    		SensorWriteIndex = 0;
    	}
}

void isr_panic_timer(void)
{
	(e1.real != 0) ? (e1.real--) : (e1.real = 0);
	(e2.real != 0) ? (e2.real--) : (e2.real = 0);
	(e3.real != 0) ? (e3.real--) : (e3.real = 0);
	(e4.real != 0) ? (e4.real--) : (e4.real = 0);

	X32_QR_a0 = e1.real;
	X32_QR_a1 = e2.real;
	X32_QR_a2 = e3.real;
	X32_QR_a3 = e4.real;
}

void Engines_init(void){
	e1.EngineSetpoint = 0;
	e2.EngineSetpoint = 0;
	e3.EngineSetpoint = 0;
	e4.EngineSetpoint = 0;

	e1.real = 0;
	e2.real = 0;
	e3.real = 0;
	e4.real = 0;

	/*Copy pasted from example*/
    X32_timer_per = 2 * CLOCKS_PER_MS;
    SET_INTERRUPT_VECTOR(INTERRUPT_TIMER1, &isr_timer);
    SET_INTERRUPT_PRIORITY(INTERRUPT_TIMER1, 22);
    ENABLE_INTERRUPT(INTERRUPT_TIMER1);
}

void EnginePANIC(void){
    DISABLE_INTERRUPT(INTERRUPT_TIMER1);
    X32_timer_per = 20 * CLOCKS_PER_MS;
    SET_INTERRUPT_VECTOR(INTERRUPT_TIMER1, &isr_panic_timer);
    ENABLE_INTERRUPT(INTERRUPT_TIMER1);

	SetEngineValues (0,0,0,0);
}

/**
 * this fucntions should be used to set new engine vaules
 */
void SetEngineValues(unsigned short p1, unsigned short p2, unsigned short p3, unsigned short p4){
	/*clip values at maximum and assing*/
	(p1 < MAX_ENGINE_POWER) ? (e1.EngineSetpoint = p1) : (e1.EngineSetpoint = MAX_ENGINE_POWER);
	(p2 < MAX_ENGINE_POWER) ? (e2.EngineSetpoint = p2) : (e2.EngineSetpoint = MAX_ENGINE_POWER);
	(p3 < MAX_ENGINE_POWER) ? (e3.EngineSetpoint = p3) : (e3.EngineSetpoint = MAX_ENGINE_POWER);
	(p4 < MAX_ENGINE_POWER) ? (e4.EngineSetpoint = p4) : (e4.EngineSetpoint = MAX_ENGINE_POWER);
}


bool EnginesOff(void){
	if(e1.real || e2.real || e3.real || e4.real){
		return false;
	}
	return true;
}

void printEngineValues() {
	debug_printf("Engines: %d %d %d %d (%d) \n\r", e1.real, e2.real, e3.real, e4.real, EnginesOff());
}

unsigned short getEngine1(void){
	return e1.real;
}

unsigned short getEngine2(void){
	return e2.real;
}

unsigned short getEngine3(void){
	return e3.real;
}

unsigned short getEngine4(void){
	return e4.real;
}
