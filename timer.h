#ifndef TIMER_H
#define TIMER_H
#include <x32.h>
#include "main.h"

#define NUM_TIMERS 	3 //define number of non blocking wait timers
#define TIMER_1 	0
#define TIMER_2 	1
#define TIMER_3 	2

/*__Author: Eric Camellini__
Macros for code execution time measurement. */
#define start_measuring int *s_time = X32_ms_clock
#define stop_measuring X32_ms_clock - s_time

void delay(int);
void wait_init(uint8_t, int);
bool wait_passed(uint8_t);

#endif
