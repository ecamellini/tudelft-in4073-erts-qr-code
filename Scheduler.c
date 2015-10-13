#define SCHEDULER_GLOBAL_DEFENITIONS
#include "Scheduler.h"
#include "x32.h"
#include "main.h"
#include "LazyTimer/LazyTimer.h"

#include "debug.h"
#include "filter.h"
#include "statemachine.h"
#include "calibration.h"
#include "protocol.h"
#include "EngineControl/EngineControl.h"
#include "Logger/SensorLogger.h"

#define SetNextTask()	currentScedule++

static Tasks * currentScheduleStart;
static Tasks * currentScedule;

unsigned int totalLoopTime = 0;
unsigned int SlowTime = 0;

void sendTelemetry(void){
	telemetryData telMsg;

	if(uart_outbuffer_space() > 30){
		telMsg.avgLoopTime = totalLoopTime >> 6;
		telMsg.maxLoopTime = SlowTime;
		telMsg.currActualRoll = getCurrRoll();
		telMsg.currActualPich = getCurrPitch();
		telMsg.currActualYaw = getCurrYaw();
		telMsg.engine1 = getEngine1();
		telMsg.engine2 = getEngine2();
		telMsg.engine3 = getEngine3();
		telMsg.engine4 = getEngine4();
		telMsg.MainState = getMainState();

		protocol_send_new_message(TYPE_TELEMTERY, sizeof(telemetryData),&telMsg);
	}
}


void setSchedule(Tasks * newSchedule){
	currentScedule = newSchedule;
	currentScheduleStart = newSchedule;
}

void run(void){
	int thisLoopStartTime = 0;
	int nextLoopStartTime = 0;
	int maxAllowedLoopDuration = 10000;

	unsigned int newLoopTime;
	unsigned int loopTime[64] = {0};
	unsigned char loopIndex = 0;

	LazyTimer oneSecondTimer, telemetry_timer;

	setSchedule(&SafeMode[0]);

	initTimer(&oneSecondTimer);
	initTimer(&telemetry_timer);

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
			}
			SetNextTask();
			break;
		case CALIBRATION:
			RunCalibration();
			setState(SAFE_MODE);
			SetNextTask();
			break;
		case PANIC_:
			if(RunPanic()){
				setState(SAFE_MODE);
			}
			SetNextTask();
			break;
		case FINISHED:
			if(nextLoopStartTime < X32_us_clock){
				/*we where too slow, make adjustments to loop time*/
				SlowTime = X32_us_clock - nextLoopStartTime ;
			}

			/*do timing calculations*/
			newLoopTime = (thisLoopStartTime - X32_us_clock);
			totalLoopTime += newLoopTime;
			totalLoopTime -= loopTime[loopIndex];
			loopTime[loopIndex] = newLoopTime;


			SetNextTask();
			break;
		case SLEEP:
		default:
			setSchedule(currentScheduleStart);
			RunStateMachine();

			if(nextLoopStartTime < X32_us_clock){
				SetNextTask();
			}
			break;
		}

		if(runTimer(&telemetry_timer,250)){
			sendTelemetry();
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
	RunFilters();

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

				//test at slow rate so we can also send log messages
//				if(runTimer(&control_timer, 20)) {
//					set_next_setpoint();
//					pid_yaw_control();
//					testpid_send_log();
//					ResetTimer(&control_timer);
//				}
//			#else
//				if(runTimer(&control_timer, 2)) {
//					pid_yaw_control();
//					ResetTimer(&control_timer);
//				}
//			#endif
//			break;
//
//		case FULL_CONTROL_MODE:
//			if(TEST_MODE) {
//				//test at slow rate so we can also send log messages
//				if(runTimer(&control_timer, 5)) {
//					set_next_setpoint();
//					pid_full_control();
//					ResetTimer(&control_timer);
//				}
