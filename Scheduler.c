#define SCHEDULER_GLOBAL_DEFENITIONS
#include "Scheduler.h"
#include "x32.h"
#include "main.h"
#include "LazyTimer/LazyTimer.h"
#include "Logger/status_logger.h"
#include "pidcontroller.h"
#include "debug.h"
#include "filter.h"
#include "statemachine.h"
#include "calibration.h"
#include "protocol.h"
#include "EngineControl/EngineControl.h"
#include "Logger/SensorLogger.h"
#include "engines.h"
#include "string.h"


typedef struct functionTime{
	unsigned int nrOfExecutions;
	unsigned int executionTime;
	unsigned int totalExecutionTime;
}functionTime;

functionTime taskStatistics[30] = {0};
LazyTimer oneSecondTimer, tenSecondTimer, telemetry_timer;

static int s_time = 0;

#define START_MEASURE s_time = X32_us_clock
#define STOP_MEASURE 	taskStatistics[*currentScedule].executionTime = X32_us_clock - s_time;\
						taskStatistics[*currentScedule].totalExecutionTime += taskStatistics[*currentScedule].executionTime;\
						taskStatistics[*currentScedule].nrOfExecutions++;\

#define SetNextTask()	currentScedule++

unsigned int thisLoopStartTime = 0;
unsigned int ttp = 0;
unsigned int ttg = 0;


static Tasks * currentScheduleStart;
static Tasks * currentScedule;

unsigned int SlowTime = 0;

void resetTimingStatistics(void){
	memset(&taskStatistics[0], 0, sizeof(taskStatistics));
}

void sendTelemetry(void){
	telemetryData telMsg;

	if(uart_outbuffer_space() > 30){
		telMsg.avgLoopTime = 2000 - (taskStatistics[SLEEP].totalExecutionTime/taskStatistics[SLEEP].nrOfExecutions);
		telMsg.maxLoopTime = SlowTime;
		telMsg.currActualRoll = fp_int_i(FILTER_VAL(0,1), FILTER_PREC); //getCurrRoll();
		telMsg.currActualPich = sensors[0][filterReadIndex[0]] - sensorBaseOffsets[0];//getCurrPitch();
		telMsg.currActualYaw = getCurrYaw();
		telMsg.engine1 = getEngine1();
		telMsg.engine2 = getEngine2();
		telMsg.engine3 = getEngine3();
		telMsg.engine4 = getEngine4();
		telMsg.MainState = getMainState();

		protocol_send_new_message(TYPE_TELEMTERY, sizeof(telemetryData),&telMsg);
	}
}

void debugging_stuff(void){

	if(runTimer(&telemetry_timer,250)){
		ResetTimer(&telemetry_timer);
		sendTelemetry();
	}

	/* The code below will always be executed after every task and
	 * has therefore super high priority */
	if(runTimer(&oneSecondTimer, 1000)) {
		printlogsendstatus();
		led_toggle(LED_1S_RATE);
		ResetTimer(&oneSecondTimer);
	}

//	if(runTimer(&tenSecondTimer, 10000)){
//		ResetTimer(&tenSecondTimer);
//		debug_printf("filter: %d x %d", taskStatistics[FILTERING].nrOfExecutions, taskStatistics[FILTERING].totalExecutionTime/taskStatistics[FILTERING].nrOfExecutions);
//		debug_printf("protocol: %d x %d", taskStatistics[PROTOCOL].nrOfExecutions, taskStatistics[PROTOCOL].totalExecutionTime/taskStatistics[PROTOCOL].nrOfExecutions);
//		debug_printf("sleep: %d x %d", taskStatistics[SLEEP].nrOfExecutions, taskStatistics[SLEEP].totalExecutionTime/taskStatistics[SLEEP].nrOfExecutions);
//		debug_printf("sleep: %d x %d", taskStatistics[YAW_CONTROL].nrOfExecutions, taskStatistics[YAW_CONTROL].totalExecutionTime/taskStatistics[YAW_CONTROL].nrOfExecutions);
//		printEngineValues();
//		debug_printf(" ");
//	}
}


void setSchedule(Tasks * newSchedule){
	currentScedule = newSchedule;
	currentScheduleStart = newSchedule;
}

void run(void){
	setSchedule(&SafeMode[0]);

	initTimer(&oneSecondTimer);
	initTimer(&telemetry_timer);
//	initTimer(&tenSecondTimer);

	while(!KickMain); /*wait for synchornization*/
	KickMain = false;

	while(1){
		switch(*currentScedule){
		case FILTERING:
			START_MEASURE;
			RunFilters();
			STOP_MEASURE;

			SetNextTask();
			break;
		case YAW_CONTROL:
			START_MEASURE;
			pid_yaw_control();
			STOP_MEASURE;
			SetNextTask();
			break;

		case FULL_CONTROL:
			START_MEASURE;
			pid_full_control();
			STOP_MEASURE;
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
			START_MEASURE;
			RunProtocol();
			STOP_MEASURE;

			SetNextTask();
			break;
		case SENSOR_LOGGER:
			RunSensorLogger();
			log_status_line();
			SetNextTask();
			break;
		case SEND_LOG:
			//send first Sensor logger, then status logger
			if(SensorLoggerSendLog() == IDLE){
				if(status_logger_send_log() == IDLE) {
					setState(SAFE_MODE);
				}
			}
			SetNextTask();
			break;
		case CALIBRATION:
			RunCalibration();
			setState(SAFE_MODE);
			print_offsets();
			SetNextTask();
			break;
		case PANIC_:
			if(RunPanic()){
				return; /*reset the scheduler*/
			}
			SetNextTask();
			break;
		case FINISHED:
			if(KickMain){ /*we where too slow*/
				if(getFilterLack() != 1){ /*we are more than 1 ms behind*/
					skipSampleFilter();
					SlowTime++;
				}
			}
			else{
				uart_start_snd();
			}
			/*do timing calculations*/

			SetNextTask();
			START_MEASURE;/*Start timing the amount of time spent in sleep mode, hacky but intentional*/
			break;
		case SLEEP:
		default:
			RunStateMachine();
			if(KickMain){
				KickMain = false;
				STOP_MEASURE;
				setSchedule(currentScheduleStart);
			}

			debugging_stuff();
			break;
		}
	}

}

/*program witch starts the function, it also reset timing whitin filter*/
void startProgram(void){
	while(1){
		/*run all filters until we are up to date*/
		setState(SAFE_MODE);
		runFiltersFull();
		KickMain = false;

		run();
	}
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
