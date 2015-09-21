#ifndef _LAZYTIMER_H_GUARD_
#define _LAZYTIMER_H_GUARD_

#ifdef __linux_DEBUG__
#define X32_ms_clock 1 /*this is a stub*/

#else
#include "../main.h"
#include <x32.h>
#endif

typedef struct LazyTimer{
	unsigned int startTime;
	unsigned int targetTime;
	unsigned int timerRunning;
}LazyTimer;

void initTimer(LazyTimer * timer);
void ResetTimer(LazyTimer * timer);

int TimePassed(LazyTimer * timer, int PassedTime);
int runTimer(LazyTimer * timer, int waitTime);

#endif
