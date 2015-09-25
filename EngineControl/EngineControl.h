#ifndef _ENGINECONTROLL_H_GUARD_
#define _ENGINECONTROLL_H_GUARD_

void SetControls(short, short, short, short);
void RunManualControl(void);
short getLift();
void printControlValues(void);

/*telemetry functions*/
short getCurrRoll(void);
short getCurrPitch(void);
short getCurrYaw(void);


#endif
