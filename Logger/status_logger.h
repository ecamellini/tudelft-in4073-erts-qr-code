#ifndef _STATUS_LOGGER_H_
#define _STATUS_LOGGER_H_

#include "SensorLogger.h"

#define LOG_STATUS_SIZE 5000

typedef struct LogStatus {
	unsigned int timestamp;
	int8_t mode;
  uint16_t in_lift;
  int8_t in_roll;
  int8_t in_pitch;
  int8_t in_yaw;
  int8_t ae1;
  int8_t ae2;
  int8_t ae3;
  int8_t ae4;
} LogStatus;

void set_current_inputs(uint16_t l, int8_t r, int8_t p, int8_t y);
LoggerStatus status_logger_state();
void status_logger_start();
void log_status_line();

#endif
