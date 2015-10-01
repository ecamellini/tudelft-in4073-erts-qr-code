#include "fixedpoint.h"

#ifndef PIDCONTROLLER_H
#define PIDCONTROLLER_H

	#define PID_DEFAULT_PRECISION	14
	//PITCH2PHI = 1/pid_freq * 5 -> acc sensor values * 2 and gyro sensor values * 10 -> tranfer from gyro to accel = * 5
	//todo make P2PHI FixedPoint
	#define P2PHI					(1/500) * 5


	/*typedef struct pid_params {
		bool initialised;
		FixedPoint integral;
		FixedPoint derivative;
		FixedPoint prev_error;

		FixedPoint P_param;
		FixedPoint I_param;
		FixedPoint D_param;
	} PIDParams;*/

	void pid_set_params(int Py_n, int Dy_n, int Ppr_n);
	void pid_update_engines(void);
	void pid_yaw_control(void);
	void pid_full_control(void);

	static void _pid_yaw_controller(void);
	static void _pid_pitch_controller(void);
	static void _pid_roll_controller(void);

#endif
