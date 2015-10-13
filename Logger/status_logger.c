#include "status_logger.c"
#include "main.h"
#include "x32.h"
#include "debug.h"
#include "engines.h"

log_status log[LOG_STATUS_SIZE];
int log_index = 0;

//Raw incoming values from the PC;
uint16_t pc_lift;
int8_t pc_oll;
int8_t pc_pitch;
int8_t pc_yaw;

void log_status_line(){
  if(log_index < LOG_STATUS_SIZE){
    log[log_index]->timestamp = X32_us_clock;
    log[log_index]->in_lift = pc_lift;
    log[log_index]->in_roll = pc_roll;
    log[log_index]->in_pitch = pc_pitch;
    log[log_index]->in_yaw = pc_yaw;
    log[log_index]->ae1 = getEngine1();
    log[log_index]->ae2 = getEngine2();
    log[log_index]->ae3 = getEngine3();
    log[log_index]->ae4 = getEngine4();
    log_index++;
  }else{
    debug_printf("Done status logging");
    status_logger_state = READY_TO_SEND;
    log_index = 0;
  }

}

void set_current_inputs(uint16_t l, int8_t r, int8_t p, int8_t y){
  pc_lift = l;
  pc_roll = r;
  pc_pitch = p;
  pc_yaw = y;
}

void SensorLoggerStart(void){
	status_logger_state = LOGGING;
	log_index = 0;
	debug_printf("Started status logging");
}

void print_status_log_send_progress(void){
	if(status_logger_state == SENDING)
		debug_printf("Sending status log, %d lines to go...",LOG_STATUS_SIZE - log_index);
}

status_logger_state SensorLoggerSendLog(void){
	int msg_size = sizeof(log_status);

	if(status_logger_state == READY_TO_SEND){
		status_logger_state = SENDING;
		debug_printf("Start sending status log.");
	}

	if((log_index < LOG_STATUS_SIZE) && (status_logger_state == SENDING)){
		if(uart_outbuffer_space() > BUFFERSIZE/2)
		{
			/*send log line*/
			protocol_send_new_message(TYPE_LOG_TELEMETRY, msgSize, (void *)log_index);
			log_index++;
		}
	}

	/*done sending log*/
	if(log_index == LOG_STATUS_SIZE){
		status_logger_state = IDLE;
		debug_printf("Done sending status log.");
	}

  return status_logger_state;
}
