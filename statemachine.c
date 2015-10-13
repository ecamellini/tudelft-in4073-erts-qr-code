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
#include "pidtester.h"
#include "main.h"

/**
 * Init global variables
 */
static ProgramState MainState = SAFE_MODE;
ProgramState nextState = 0;
LazyTimer StateMachineTimer, debug_timer, control_timer;

ProgramState getMainState(void){
	return MainState;
}

void initStatemachine(void){
	initTimer(&debug_timer);
	initTimer(&control_timer);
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
			#if TEST_MODE == 1
				//test at slow rate so we can also send log messages
				if(runTimer(&control_timer, 20)) {
					set_next_setpoint();
					pid_yaw_control();
					testpid_send_log();
					ResetTimer(&control_timer);
				}
			#else
				if(runTimer(&control_timer, 2)) {
					pid_yaw_control();
					ResetTimer(&control_timer);
				}
			#endif
			break;

		case FULL_CONTROL_MODE:
			if(TEST_MODE) {
				//test at slow rate so we can also send log messages
				if(runTimer(&control_timer, 5)) {
					set_next_setpoint();
					pid_full_control();
					ResetTimer(&control_timer);
				}
			}
			break;

		case SEND_LOG_MODE:
			if(SensorLoggerSendLog() != SENDING){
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
	ProgramState currentNextState = nextState;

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
				if(TEST_MODE) {
					debug_printf("TEST_MODE enabled");
				}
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

	//reset next state if not set in this function
	//choice for new state should not be remembered if requirements were not reached
	if(currentNextState == nextState) {
		nextState = MainState;
	}
}
