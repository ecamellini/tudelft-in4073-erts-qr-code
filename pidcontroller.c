/**
 * pidcontroller.c contains the functions for yaw control and rol/pitch control.
 * Actually only PD controllers are used.
 * To be able to change all parameters, these are defined as global variables.
 */

#include "pidcontroller.h"
#include "debug.h"
#include "main.h"
#include "fixedpoint.h"
#include "filter.h"
#include "calibration.h"
#include "EngineControl/EngineControl.h"

/**
 * The corrected yaw, pitch, roll and lift calculated by the controllers
 */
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

// timing variables which keep track of the delta t for the controllers
uint32_t pid_yaw_lasttime = 0;
uint32_t pid_pitch_lasttime = 0;
uint32_t pid_roll_lasttime = 0;

/**
 * Sets the pid controller parameters, actually, only the pd parameters
 */
void pid_set_params(int Py_n, int Dy_n, int P1pr_n, int P2pr_n, int C1pr_n, int C2pr_n) {
	Py = fp(Py_n, PID_DEFAULT_PRECISION);
	fp_div_fc(&Py, &Py, 100);

	Dy = fp(Dy_n, PID_DEFAULT_PRECISION);
	fp_div_fc(&Dy, &Dy, 100);

	P1pr = fp(P1pr_n, PID_DEFAULT_PRECISION);
	fp_div_fc(&P1pr, &P1pr, 100);

	P2pr = fp(P2pr_n, PID_DEFAULT_PRECISION);
	fp_div_fc(&P2pr, &P2pr, 100);

	C1pr = C1pr_n;
	C2pr = C2pr_n;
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

	error = fp((yaw - FILTER_VAL(SENS_GYRO_YAW)), PID_DEFAULT_PRECISION);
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
	 * init variables, they contain the int part of a fixed point number with precision PID_DEFAULT_PRECISION
	 * 	pitch_r: pitch angular rate,
	 * 	p_pias: pitch error,
	 * 	phi: integration of pitch_r to predict acceleration value (sphi)
	 */
	static int pitch_r = 0, p_bias = 0, phi = 0;
	int new_pitch;

	// Kalman for p, phi
	//calculate actual expected pitch rate
	pitch_r = fp_from_int(FILTER_VAL(SENS_GYRO_PITCH) - p_bias, PID_DEFAULT_PRECISION);
	//kalman filter prediction, phi
	phi = phi + fp_mul_fsi(pitch_r, P2PHI, PID_DEFAULT_PRECISION);
	//corrections based on constants C1 and C2
	phi = phi - (phi - fp_from_int(FILTER_VAL(SENS_ACC_PITCH) - p_bias, PID_DEFAULT_PRECISION)) / C1pr;
	p_bias = p_bias + (phi - fp_from_int(FILTER_VAL(SENS_ACC_PITCH) - p_bias, PID_DEFAULT_PRECISION)) / C2pr;
	// Use p, phi in cascaded P controller
	new_pitch = fp_mul_fsi(P1pr.n, (pitch_r - phi), PID_DEFAULT_PRECISION) - fp_mul_fsi(P2pr.n, pitch_r, PID_DEFAULT_PRECISION);

	cpitch = fp_int_i(new_pitch, PID_DEFAULT_PRECISION);
}

static void _pid_roll_controller() {

}
