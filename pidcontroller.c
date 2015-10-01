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
 * and the corrected versions calculated by the controllers
 */
extern short yaw, pitch, roll, lift;
short cyaw, cpitch, croll, clift;

/**
 * Controller parameters: (other names than in assignment)
 *   - Py: Proportion (P) for yaw control
 *   - Dy: Derivative (D) for yaw control
 *   - Ppr: Proportion (P) for pitch/roll control
 *   - Dpr: Derivative (D) for pitch/roll control
 */
FixedPoint Py = {fp_from_int(0.5, PID_DEFAULT_PRECISION), PID_DEFAULT_PRECISION},
		Dy = {fp_from_int(0.5, PID_DEFAULT_PRECISION), PID_DEFAULT_PRECISION},
		P1pr = {fp_from_int(0.5, PID_DEFAULT_PRECISION), PID_DEFAULT_PRECISION},
		P2pr = {fp_from_int(0.5, PID_DEFAULT_PRECISION), PID_DEFAULT_PRECISION};
int C1pr = 100;
int C2pr = 1000000;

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
void pid_set_params(int Py_n, int Dy_n, int P1pr_n) { //, int P2pr_n, int C1pr_, int C2pr_
	Py = fp(Py_n, PID_DEFAULT_PRECISION);
	fp_div_fc(&Py, &Py, 100);

	Dy = fp(Dy_n, PID_DEFAULT_PRECISION);
	fp_div_fc(&Dy, &Dy, 100);

	P1pr = fp(P1pr_n, PID_DEFAULT_PRECISION);
	fp_div_fc(&P1pr, &P1pr, 100);

	/*Dpr = fp(Dpr_n, PID_DEFAULT_PRECISION);
	fp_div_fc(&Dpr, &Dpr, 100);*/
}

/**
 * Sets the new sensor values
 */
void pid_set_sensors() {
	//todo implement when is know in which format they are delivered
}

/**
 * Passes the calculated values to the engine controller
 */
void pid_update_engines() {
	calculateEngineValues(croll, cpitch, cyaw, lift);
}

/**
 * Calculates corrected yaw value and updates engine values
 */
void pid_yaw_control() {
	_pid_yaw_controller();
	calculateEngineValues(roll, pitch, cyaw, lift);
}


/**
 * Calculates corrected values for yaw, pitch and roll. Depends on pid_yaw_control().
 */
void pid_full_control() {
	//calculate yaw, pitch and roll
	_pid_yaw_controller();
	_pid_pitch_controller();
	_pid_roll_controller();

	//and update engine values
	calculateEngineValues(croll, cpitch, cyaw, lift);

}

/*
 * Calculates the corrected yaw by using a PD controller and one of the gyroscope sensors.
 */
static void _pid_yaw_controller() {
	static FixedPoint prev_error;
	FixedPoint error = {0}, derror = {0}, new_yaw = {0}, div = {0}, dt = {0};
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

	//calculate and save corrected engine value
	cyaw = fp_int(&new_yaw);

	//save ms time for next run
	pid_yaw_lasttime = X32_ms_clock;
}

static void _pid_pitch_controller() {
	/*
	 * init variables
	 * 	pitch_r: pitch angular rate,
	 * 	p_pias: pitch error,
	 * 	phi: integration of pitch_r to predict acceleration value (sphi)
	 */
	static pitch_r = 0, p_bias = 0, phi = 0;
	FixedPoint new_pitch;

	// Kalman for p, phi
	//calculate actual expected pitch rate
	pitch_r = gyro_1 - p_bias;
	//kalman filter prediction
	phi = phi + pitch_r * P2PHI;
	//corrections based on constants C1 and C2
	phi = phi - (phi - acc_1) / C1pr;
	p_bias = p_bias + (phi - acc_1) / C2pr;
	// Use p, phi in cascaded P controller
	new_pitch = P1pr * (pitch - phi) - P2pr * pitch_r;

	cpitch = fp_int(&new_pitch);
}

static void _pid_roll_controller() {

}
