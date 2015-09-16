
#include "main.h"

#ifndef TIMER_H
#define TIMER_H

	#define NUM_TIMERS 	3 //define number of non blocking wait timers
	#define TIMER_1 	0
	#define TIMER_2 	1
	#define TIMER_3 	2

	void delay(int);
	void wait_init(uint8_t, int);
	bool wait_passed(uint8_t);

#endif
