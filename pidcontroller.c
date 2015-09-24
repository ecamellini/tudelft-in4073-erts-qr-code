/**
 * pidcontroller.c contains the functions for yaw control and rol/pitch control.
 * Actually only PD controllers are used.
 * To be able to change all parameters, these are defined as global variables.
 */

#include "pidcontroller.h"
#include "debug.h"
#include "main.h"
#include "fixedpoint.h"

/**
 * Controller parameters: (other names than in assignment)
 *   - Py: Proportion (P) for yaw control
 *   - Dy: Derivative (D) for yaw control
 *   - Ppr: Proportion (P) for pitch/roll control
 *   - Dpr: Derivative (D) for pitch/roll control
 */

FixedPoint Py, Dy, Ppr, Dpr;

/**
 * Sensor values, updated by the filter/calibration module
 */
int acc_1, acc_2, acc_3, gyro_1, gyro_2, gyro_3;

/**
 * Sets the pid controller parameters, actually, only the pd parameters
 */
void pid_set_params(int Py_n, int Dy_n, int Ppr_n, int Dpr_n) {
	Py.n = Py_n;
	Py.p = PID_DEFAULT_PRECISION;
	Dy.n = Dy_n;
	Dy.p = PID_DEFAULT_PRECISION;
	Ppr.n = Ppr_n;
	Ppr.p = PID_DEFAULT_PRECISION;
	Dpr.n = Dpr_n;
	Dpr.p = PID_DEFAULT_PRECISION;
}

/**
 * Sets the new sensor values
 */
void pid_set_sensors() {
	//todo implement when is know in which format they are delivered
}

/*
 * Not usable yet
 */
void pid_yaw_control(int setpoint, int curr_value, FixedPoint dt, FixedPoint* nvalue) {
	static FixedPoint prev_error;
	FixedPoint error, derror;
	FixedPoint div;

	error = fp((setpoint - curr_value), PID_DEFAULT_PRECISION);
	fp_min(&derror, &error, &prev_error);

	// ret = Py*error + (error - prev_error)/dt
	fp_mul(nvalue, &Py, &error);


	//fp_min(nvalue, &error, &prev_error);
	/*fp_plus(
		nvalue,
		fp_mul(nvalue, &Py, &error),
		fp_div(
			&div,
			fp_min(&div, &error, &prev_error),
			&dt
		)
	);*/

	prev_error = error;
}

void pid_pitch_control() {

}

void pid_roll_control() {

}

/*void pid_reset(PIDParams *params) {
	params->derivative = 0;
	params->integral = 0;
	params->prev_error = 0;
}

void pid_set_params(PIDParams *params, FixedPoint Pp, FixedPoint Ip, FixedPoint Dp) {
	params->P_param = Pp;
	params->I_param = Ip;
	params->D_param = Dp;
}

FixedPoint pid_calculate(PIDParams *params, int dt, int setpoint, int curr_value) {

}*/
