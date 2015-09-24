#include "fixedpoint.h"

#ifndef PIDCONTROLLER_H
#define PIDCONTROLLER_H

	#define PID_DEFAULT_PRECISION	14

	/*typedef struct pid_params {
		bool initialised;
		FixedPoint integral;
		FixedPoint derivative;
		FixedPoint prev_error;

		FixedPoint P_param;
		FixedPoint I_param;
		FixedPoint D_param;
	} PIDParams;*/

	void pid_set_params(int Py_n, int Dy_n, int Ppr_n, int Dpr_n);
	void pid_yaw_control(int setpoint, int curr_value, FixedPoint dt, FixedPoint* nvalue);

#endif
