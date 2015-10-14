#include "fixedpoint.h"
#include "pidtester.h"

#ifndef PIDCONTROLLER_H
#define PIDCONTROLLER_H

	#define PID_PREC	14		//default precision
	//PITCH2PHI = 1/pid_freq * 5 -> acc sensor values * 2 and gyro sensor values * 10 -> tranfer from gyro to accel = * 5
	//todo make P2PHI FixedPoint
	#define P2PHI					fp_int_i(0.008,PID_PREC) //(max_gyro/max_acc)*(avg(area of 90 deg movement)/(time of movement * controller frequency)

	#if TEST_MODE == TEST_DATA
		#define FILTER_VAL(X)		test_filter_data[X][test_read_index]
	#elif TEST_MODE ==  SENSOR_DATA
		#define FILTER_VAL(X)		(sensors[X][SensorWriteIndex] - sensor_offsets[X])
	#else
		#define FILTER_VAL(X)		filterOutput[X][filterReadIndex[X]]
	#endif

	void pid_set_params(int, int, int, int, int);
	void pid_update_engines(void);
	void pid_yaw_control(void);
	void pid_full_control(void);

	static void _pid_yaw_controller(void);
	static void _pid_pitch_controller(void);
	static void _pid_roll_controller(void);

	extern short cyaw, cpitch, croll, clift;

#endif
