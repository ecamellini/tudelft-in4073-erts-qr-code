#include "fixedpoint.h"

#ifndef PIDCONTROLLER_H
#define PIDCONTROLLER_H

	#define PID_DEFAULT_PRECISION	14

	void pid_set_params(int Py_n, int Dy_n, int Ppr_n);
	void pid_yaw_control();

#endif
