#include "statemachine.h"
#include "engines.h"
#include "LazyTimer/LazyTimer.h"
#include "Logger/logger.h"

static ProgramState MainState = MANUAL_MODE;
unsigned int FirstTime = 1;

void RunStateMachine(void){
	LazyTimer StateMachineTimer;
	initTimer(&StateMachineTimer);

	while(1)
	{
		switch(MainState){
		case SAFE_MODE:
			if(FirstTime){
				FirstTime = 0;
				SetEngineValues (0,0,0,0);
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
					SetupEngines();
					MainState = SAFE_MODE;
					FirstTime = 1;
				}
			}
			break;

		case MANUAL_MODE:
			/*check for new instructions*/

			/*do new instructions*/

			break;

		case CALIBRATION_MODE: break;

		case YAW_CONTROLL_MODE: break;

		case FULL_CONTROLL_MODE: break;

		case SEND_LOG_MODE:
			SendLog();
			MainState = SAFE_MODE;
			break;

		default:
			MainState = PANIC_MODE;
			break;
		}
	}
}

void PANIC(void){
	MainState = PANIC_MODE;
}
