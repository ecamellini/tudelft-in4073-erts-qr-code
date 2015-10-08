#define SCHEDULER_GLOBAL_DEFENITIONS
#include "Scheduler.h"
#include "x32.h"
#include "main.h"
#include "LazyTimer/LazyTimer.h"

#include "filter.h"
#include "statemachine.h"
#include "calibration.h"
#include "protocol.h"
#include "EngineControl/EngineControl.h"
#include "Logger/SensorLogger.h"

#define SetNextTask()	currentScedule++

static Tasks * currentScedule = SafeMode;

void setSchedule(Tasks * newSchedule){
	currentScedule = newSchedule;
}

void run(void){
	unsigned int thisLoopStartTime = 0;
	unsigned int nextLoopStartTime = 0;
	unsigned int maxAllowedLoopDuration = 10000;
	LazyTimer oneSecondTimer;

	initTimer(&oneSecondTimer);

	while(1){
		switch(*currentScedule){
		case START:
			/*set timers for this loop*/
			thisLoopStartTime = X32_us_clock;
			nextLoopStartTime = X32_us_clock + maxAllowedLoopDuration;

			SetNextTask();
			break;
		case FILTERING:
			RunFilters();
			SetNextTask();
			break;
		case YAW_CONTROL:

			SetNextTask();
			break;
		case PITCH_CONTROL:

			SetNextTask();
			break;
		case ROLL_CONTROL:

			SetNextTask();
			break;
		case ENGINE_CONTROL:
			RunManualControl();
			SetNextTask();
			break;
		case PROTOCOL:
			RunProtocol();
			SetNextTask();
			break;
		case SENSOR_LOGGER:
			RunSensorLogger();
			SetNextTask();
			break;
		case SEND_LOG:
			if(SensorLoggerSendLog() != SENDING){
				setState(SAFE_MODE);
				SetNextTask();
			}
			break;
		case CALIBRATION:
			RunCalibration();
			setState(SAFE_MODE);
			SetNextTask();
			break;
		case PANIC_:
			if(RunPanic()){
				setState(SAFE_MODE);
				SetNextTask();
			}
			break;
		case FINISHED:
			if(nextLoopStartTime < X32_us_clock){
				/*we where too slow, make adjustments to loop time if nessesary*/
			}

			/*do timing calculations*/

			/*check if we need to send telemetry*/

			SetNextTask();
			break;
		case SLEEP:
		default:
			RunStateMachine();
			if(nextLoopStartTime < X32_us_clock){
				SetNextTask();
			}
			break;
		}

		/* The code below will always be executed after every task and
		 * has therefore super high priority */
		if(runTimer(&oneSecondTimer, 1000)) {
			printlogsendstatus();
			led_toggle(LED_1S_RATE);
			ResetTimer(&oneSecondTimer);
		}
	}
}

void startProgram(void){
	/*run all filters until we are up to date*/
	run();
}


/* Dependencies
 * Filtering 			-> Control loops -> Engine Control
 * Protocol (receive) 	-> Control loops
 * 					|
 * 					|	-> Update_StateMachine
 *
 * Sensor_Logger
 * Protocol (send)
 */
