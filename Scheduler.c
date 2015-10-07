#include "x32.h"
#include "main.h"
#include "LazyTimer/LazyTimer.h"

#include "filter.h"
#include "statemachine.h"
#include "EngineControl/EngineControl.h"
#include "Logger/SensorLogger.h"


#define MAX_LOOP_DURATION 10000 /*in micro seconds*/
#define SetNextTask()	currentScedule++

typedef enum {	START,					// Starts all timers for monitoring of the current schedule
				FILTERING,				// Calculates ALL filters until there are no new values available
				SENSOR_LOGGER,			// Logs all values until no more are available
				SEND_LOG,           	// Send all data in the sensor logger
				UPDATE_STATEMACHINE,	// Check for a state change in the system
				YAW_CONTROL,        	// Run yaw control loop
				PITCH_CONTROL,      	// Run pitch control loop
				ROLL_CONTROLL,      	// Run Roll control loop
				ENGINE_CONTROL,     	// Calculate actual engine values
				PROTOCOL,           	// Check for incoming messages (sending is asynchronous)
				FINISHED,           	// Finish current schedule, Do time analysis, change schedule/deadline if necessary
				SLEEP                	// Do nothing and wait until next loop
} Tasks;

Tasks YawControlMode[] = {START, YAW_CONTROL, ENGINE_CONTROL, FILTERING, PROTOCOL, UPDATE_STATEMACHINE, SENSOR_LOGGER, IDLE};
Tasks SendLogMode[] = {SENSOR_LOGGER, UPDATE_STATEMACHINE, IDLE};
Tasks SafeMode[] = {FILTERING, PROTOCOL, UPDATE_STATEMACHINE, SENSOR_LOGGER, IDLE};

void run(void){
	unsigned int thisLoopStartTime = 0;
	unsigned int nextLoopStartTime = 0;
	Tasks * currentScedule = SafeMode;
	LazyTimer oneSecondTimer;

	initTimer(&oneSecondTimer);

	while(1){
		switch(*currentScedule){
		case START:
			/*set timers for this loop*/
			thisLoopStartTime = X32_us_clock;
			nextLoopStartTime = X32_us_clock + MAX_LOOP_DURATION;

			SetNextTask();
			break;
		case FILTERING:
			RunFilters();
			SetNextTask();
			break;
		case UPDATE_STATEMACHINE:
			RunStateMachine();
			SetNextTask();
			break;
		case YAW_CONTROL:

			SetNextTask();
			break;
		case PITCH_CONTROL:

			SetNextTask();
			break;
		case ROLL_CONTROLL:

			SetNextTask();
			break;
		case ENGINE_CONTROL:
			RunManualControl();
			SetNextTask();
			break;
		case PROTOCOL:

			SetNextTask();
			break;
		case SENSOR_LOGGER:
			RunSensorLogger();
			SetNextTask();
			break;
		case SEND_LOG:
			if(SensorLoggerSendLog() != SENDING){
				SetNextTask();
			}
			break;
		case FINISHED:
			if(nextLoopStartTime < X32_us_clock){
				/*we where too slow, make adjustments to loop time if nessesary*/
			}

			/*do timing calculations*/

			SetNextTask();
			break;
		case SLEEP:
		default:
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
