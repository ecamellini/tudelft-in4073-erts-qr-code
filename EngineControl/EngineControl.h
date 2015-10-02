#ifndef _ENGINECONTROLL_H_GUARD_
#define _ENGINECONTROLL_H_GUARD_

void SetControls(short, short, short, short);
void RunManualControl(void);
void calculateEngineValues(short, short, short, short);
short getLift();
void printControlValues(void);

#define MIN_ENGINE_VALUE 250

/*telemetry functions*/
short getCurrRoll(void);
short getCurrPitch(void);
short getCurrYaw(void);

extern short yaw, pitch, roll, lift;

#endif
