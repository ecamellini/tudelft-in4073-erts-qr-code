#ifndef PIDTESTER_H
#define PIDTESTER_H

	#define FILTER_DATA	0
	#define TEST_DATA	1
	#define SENSOR_DATA	2

	#define TEST_MODE		FILTER_DATA
	#define TEST_DATA_L 	250

	#define TEST_MODE_DIV	50

	extern short test_setpoint_data[TEST_DATA_L];
	extern short test_filter_data[6][TEST_DATA_L];
	extern int test_read_index;

	void set_next_setpoint();
	void testpid_send_log();

#endif
