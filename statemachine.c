#include <stdlib.h>
#include "statemachine.h"
#include "EngineControl/EngineControl.h"
#include "engines.h"
#include "debug.h"
#include "LazyTimer/LazyTimer.h"
#include "Logger/SensorLogger.h"
#include "protocol.h"
#include "filter.h"
#include "pidcontroller.h"
#include "calibration.h"
#include "main.h"
#include "Scheduler.h"

/**
 * Init global variables
 */
static ProgramState MainState = SAFE_MODE;
ProgramState nextState = 0;

ProgramState getMainState(void){
	return MainState;
}

/*__Author: Eric Camellini__
Function to exit the program and returning to the fpga boot_loader. */
void end_program(){
	debug_printf("QR program terminated.");
	led_all_off();
	exit(0);
}

void PANIC(void){
	setState(PANIC_MODE);
}

/**
 * setState is called from e.g. the protocol module to set the state machine to a certain mode.
 * For some mode checks have to be done before change is valid.
 */
void setState(uint8_t state) {
	nextState = state;
}

void RunStateMachine(void){
	ProgramState currentState = MainState;

	//save compute power if state does not have to be changed
	if(nextState == MainState) {
		return;
	}

	switch(nextState) {
		case SAFE_MODE:
			// safe state can only be entered if previous mode was panic or engine values are 0?
			if(EnginesOff()) {
				MainState = SAFE_MODE;
				debug_printf("Entering SAFE_MODE");
				setSchedule(SafeMode);
			}
			else if(MainState != PANIC_MODE) {
				setState(PANIC_MODE);
			}
			break;

		case PANIC_MODE:
			// panic mode can always be entered, except when we're in safe mode (then we are already safe)
			if(MainState != SAFE_MODE) {
				MainState = PANIC_MODE;
				debug_printf("Entering PANIC_MODE");
				/*start panic*/
				EnginePANIC();
				setSchedule(PanicMode);
			}
			break;

		case MANUAL_MODE:
			if(controlsZero()) {
				debug_printf("Entering MANUAL_MODE");
				MainState = MANUAL_MODE;
				setSchedule(ManualMode);
			} else {
				debug_printf("MANUAL_MODE - Controls not zero!");
			}
			break;

		case CALIBRATION_MODE:
			if(MainState == SAFE_MODE) {
				debug_printf("Entering CALIBRATION_MODE");
				MainState = CALIBRATION_MODE;
				setSchedule(CalibrationMode);
			}
			break;

		case YAW_CONTROL_MODE:
			if((MainState == SAFE_MODE) && (is_calibrated())) {
				debug_printf("Entering YAW_CONTROL_MODE");
				setSchedule(YawControlMode);
				MainState = YAW_CONTROL_MODE;
			} else {
				debug_printf("Error! Sensors not calibrated!");
			}
			break;

		case FULL_CONTROL_MODE:
			//Remember to check for calibration
			break;

		case SEND_LOG_MODE:
			//logs can only be send in safe mode, after sending logs state returns automatically to safe
			if(MainState == SAFE_MODE) {
				if(SensorLoggerStatus() == READY_TO_SEND){
					debug_printf("Entering SEND_LOG_MODE");
					MainState = SEND_LOG_MODE;
					setSchedule(SendLogMode);
				}
			}
			break;

		case EXIT_MODE:
			if(MainState == SAFE_MODE){
				MainState = EXIT_MODE;
				end_program();
			}
			break;

		default:
			break;
	}

	if(MainState != currentState) {
		//debug that mode has changed
		debug_printf("Mode changed: %d->%d", currentState, MainState);
	}

	//reset next state, choice for new state should not be remembered if requirements were not reached
	nextState = MainState;
}
