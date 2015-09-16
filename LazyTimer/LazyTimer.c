#include "LazyTimer.h"

void initTimer(LazyTimer * timer){
	timer->startTime = 0;
	timer->timerRunning = 0;
}

void StartTimer(LazyTimer * timer){
	timer->startTime = X32_ms_clock;
	timer->timerRunning = 1;
}

int TimePassed(LazyTimer * timer, int PassedTime){
	if(timer->timerRunning){
		if(timer->startTime + PassedTime > X32_ms_clock){
			return 1;
		}
	}
	return 0;
}

void ResetTimer(LazyTimer * timer){
	timer->startTime = 0;
	timer->timerRunning = 0;
}

#ifdef __linux_DEBUG__

int main(void){
	return 0;
}

#endif
