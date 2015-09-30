/**
 * pidcontroller.c contains the functions for yaw control and rol/pitch control.
 * Actually only PD controllers are used.
 * To be able to change all parameters, these are defined as global variables.
 */

#include "pidcontroller.h"
#include "debug.h"
#include "main.h"
#include "fixedpoint.h"
#include "EngineControl/EngineControl.h"

/**
 * The yaw, pitch, roll and lift set points from EngineControl.c
 */
extern short yaw, pitch, roll, lift;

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
//todo replace in code with extern variable from filter
int acc_1 = 0, acc_2 = 0, acc_3 = 0, gyro_1 = 0, gyro_2 = 0, gyro_3 = 0;

// timing variables which keep track of the delta t for the controllers
uint32_t pid_yaw_lasttime = 0;
uint32_t pid_pitch_lasttime = 0;
uint32_t pid_roll_lasttime = 0;

/**
 * Sets the pid controller parameters, actually, only the pd parameters
 */
void pid_set_params(int Py_n, int Dy_n, int Ppr_n) { //, int Dpr_n
	Py = fp(Py_n, PID_DEFAULT_PRECISION);
	fp_div_fc(&Py, &Py, 100);

	Dy = fp(Dy_n, PID_DEFAULT_PRECISION);
	fp_div_fc(&Dy, &Dy, 100);

	Ppr = fp(Ppr_n, PID_DEFAULT_PRECISION);
	fp_div_fc(&Ppr, &Ppr, 100);

	/*Dpr = fp(Dpr_n, PID_DEFAULT_PRECISION);
	fp_div_fc(&Dpr, &Dpr, 100);*/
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
void pid_yaw_control() {
	static FixedPoint prev_error;
	FixedPoint error = {0,0}, derror = {0,0}, new_yaw = {0,0}, div = {0,0}, dt = {0,0};
	char buf[15];

	error = fp((yaw - gyro_3), PID_DEFAULT_PRECISION);
	dt = fp((X32_ms_clock - pid_yaw_lasttime), PID_DEFAULT_PRECISION);
	fp_div_fc(&dt, &dt, 1000);

	// PD controller: ret = Py*error + (error - prev_error)/dt
	fp_plus_f(
		&new_yaw,
		fp_mul(&new_yaw, &Py, &error),
		fp_div(
			&div,
			fp_min(&div, &error, &prev_error),
			&dt
		)
	);

	//simple P controller: ret = Py*error
	//fp_mul(&new_yaw, &Py, &error);

	prev_error = error;

	//fp_print(&new_yaw, buf);
	//debug_printf("y %d ny %d", yaw, fp_int(&new_yaw));

	//calculate and set engine values
	calculateEngineValues(roll, pitch, fp_int(&new_yaw), lift);

	//save ms time for next run
	pid_yaw_lasttime = X32_ms_clock;
}

void pid_pitch_control() {

}

void pid_roll_control() {

}
