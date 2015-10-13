#include <stdlib.h>
#include "statemachine.h"
#include "EngineControl/EngineControl.h"
#include "engines.h"
#include "debug.h"
#include "LazyTimer/LazyTimer.h"
#include "Logger/SensorLogger.h"
#include "Logger/status_logger.h"
#include "protocol.h"
#include "filter.h"
#include "pidcontroller.h"
#include "calibration.h"
#include "main.h"

/**
 * Init global variables
 */
static ProgramState MainState = SAFE_MODE;
ProgramState nextState = 0;
LazyTimer StateMachineTimer, debug_timer;

LoggerStatus s1;
LoggerStatus s2;

ProgramState getMainState(void){
	return MainState;
}

void initStatemachine(void){
	initTimer(&debug_timer);
}

/*__Author: Eric Camellini__
Function to exit the program and returning to the fpga boot_loader. */
void end_program(){
	debug_printf("QR program terminated.");
	led_all_off();
	exit(0);
}

void RunStateMachine(void) {

	//check if state changes before running state machine
	changeState();

	if(runTimer(&debug_timer, 1000)){
		ResetTimer(&debug_timer);
		//debug_printf("Mainstate = %d, Nextstate = %d", MainState, nextState);
	  printlogsendstatus();
		print_status_log_send_progress();
	}

	switch(MainState){
		case SAFE_MODE:
			/*no specific tasks need to be done.*/
			SetEngineValues (0,0,0,0);
			break;

		case PANIC_MODE:
			SetEngineValues(0,0,0,0);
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

		case CALIBRATION_MODE:
			calibrate();
			debug_printf("Calibration performed.\n");
			print_offsets();
			setState(SAFE_MODE);
			break;

		case YAW_CONTROL_MODE:
			//call yaw controller
			pid_yaw_control();
			break;

		case FULL_CONTROL_MODE:
			break;

		case SEND_LOG_MODE:
			s1 = SensorLoggerSendLog();
			s2 = status_logger_send_log();
			if( s1 != SENDING &&  s2 != SENDING){
					setState(SAFE_MODE);
			}
			break;

		case EXIT_MODE:
			end_program();
			break;

		default:
			setState(PANIC_MODE);
			break;
	}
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

void changeState() {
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
				ResetTimer(&StateMachineTimer);
			}
			break;

		case MANUAL_MODE:
			if(controlsZero()) {
				debug_printf("Entering MANUAL_MODE");
				MainState = MANUAL_MODE;
			} else {
				debug_printf("MANUAL_MODE controls error");
			}
			break;

		case CALIBRATION_MODE:
			if(MainState == SAFE_MODE) {
				debug_printf("Entering CALIBRATION_MODE");
				MainState = CALIBRATION_MODE;
			}
			break;

		case YAW_CONTROL_MODE:
			if((MainState == SAFE_MODE) && (is_calibrated())) {
				debug_printf("Entering YAW_CONTROL_MODE");
				MainState = YAW_CONTROL_MODE;
			} else {
				debug_printf("YAW_CONTROL_MODE error");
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
				}
				if(status_logger_state() == READY_TO_SEND){
					MainState = SEND_LOG_MODE;
				}
			}
			break;

		case EXIT_MODE:
			if(MainState == SAFE_MODE){
				MainState = EXIT_MODE;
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
