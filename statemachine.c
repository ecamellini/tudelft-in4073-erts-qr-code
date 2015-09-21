#include "statemachine.h"
#include "EngineControl/EngineControl.h"
#include "engines.h"
#include "debug.h"
#include "LazyTimer/LazyTimer.h"
#include "Logger/logger.h"

static ProgramState MainState = SAFE_MODE;
ProgramState nextState;

unsigned int FirstTime = 1;
LazyTimer StateMachineTimer;

void RunStateMachine(void) {
	//check if state changes before running state machine
	changeStateCheck();

	switch(MainState){
		case SAFE_MODE:
			if(FirstTime){
				FirstTime = 0;
				SetEngineValues(0, 0, 0, 0);
			}
			break;

		case PANIC_MODE:
			if(FirstTime){
				FirstTime = 0;
				EnginePANIC();
				ResetTimer(&StateMachineTimer);
			}

			if(EnginesOff()){
				if(runTimer(&StateMachineTimer, 2000)){
					setState(SAFE_MODE);
					Engines_init();
				}
			}
			break;

		case MANUAL_MODE:
			// instructions are set from the protocol module
			// update engine values
			RunManualControl();
			break;

		case CALIBRATION_MODE: break;

		case YAW_CONTROLL_MODE: break;

		case FULL_CONTROLL_MODE: break;

		case SEND_LOG_MODE:
			SendLog();
			setState(SAFE_MODE);
			break;

		default:
			setState(PANIC_MODE);
			break;
	}
}

void PANIC(void){
	MainState = PANIC_MODE;
}

/**
 * setState is called from e.g. the protocol module to set the state machine to a certain mode.
 * For some mode checks have to be done before change is valid.
 */
void setState(uint8_t state) {
	nextState = state;
}

void changeStateCheck() {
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
			}
			else if(MainState != PANIC_MODE) {
				setState(PANIC_MODE);
			}
			break;

		case PANIC_MODE:
			// panic mode can alway be entered
			MainState = PANIC_MODE;
			break;

		case MANUAL_MODE:
			if(controlsZero()) {
				MainState = MANUAL_MODE;
			}
			break;

		case CALIBRATION_MODE:
			break;

		case YAW_CONTROLL_MODE:
			break;

		case FULL_CONTROLL_MODE:
			break;

		case SEND_LOG_MODE:
			//logs can only be send in safe mode, after sending logs state returns automatically to safe
			if(MainState == SAFE_MODE) {
				MainState = SEND_LOG_MODE;
			}
			break;

		default:
			break;
	}

	if(MainState != currentState) {
		//reset first time flag
		FirstTime = 1;
		//debug that mode has changed
		debug_printf("Mode changed: %d->%d \n\r", currentState, MainState);
	}
}
