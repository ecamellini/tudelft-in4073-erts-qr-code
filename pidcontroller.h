#include "main.h"
#include "fixedpoint.h"
#include "pidtester.h"

#ifndef PIDCONTROLLER_H
#define PIDCONTROLLER_H

	#define PID_PREC	12		//default precision
	#define P2PHI		(int)fp_from_int(0.008,PID_PREC) //(max_gyro/max_acc)*(avg(area of 90 deg movement)/(time of movement * controller frequency)
	#define PID_DT		(int)fp_from_int(1/500,PID_PREC) //dt is now fixed, controller runs at 500Hz

	#if TEST_MODE == TEST_DATA
		#define FILTER_VAL(X)		test_filter_data[X][test_read_index]
	#elif TEST_MODE ==  SENSOR_DATA
		#define FILTER_VAL(X)		(sensors[X][SensorWriteIndex] - sensor_offsets[X])*6
	#else
		#define FILTER_VAL(X)		filterOutput[X][filterReadIndex[X]]
	#endif

	void pid_set_params(int, int, int, int, int);
	void pid_update_engines(void);
	void pid_yaw_control(void);
	void pid_full_control(void);

	static void _pid_yaw_controller(void);
	//static void _pid_pitch_roll_controller(short*, byte, byte);
	static void _pid_pitch_controller(void);
	static void _pid_roll_controller(void);

	extern short cyaw, cpitch, croll, clift;

#endif
