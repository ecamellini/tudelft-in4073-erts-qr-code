#include <x32.h>
#include "main.h"
#include "timer.h"

int wait_timer[NUM_TIMERS];

/**
 * delay -- busy-wait for ms milliseconds
 *
 */
void delay(int ms) {
	int time = X32_ms_clock;
	while(X32_ms_clock - time < ms);
}

/**
 * init a non blocking timer
 */
void wait_init(uint8_t timer, int ms) {
	wait_timer[timer] = X32_ms_clock + ms;
}

/**
 * check if the given amount of ms (at wait_init()) has passed
 */
bool wait_passed(uint8_t timer) {
	if(X32_ms_clock - wait_timer[timer] > 0) {
		return true;
	}
	return false;
}
