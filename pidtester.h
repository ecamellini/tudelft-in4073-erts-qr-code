#ifndef PIDTESTER_H
#define PIDTESTER_H

	#define TEST_MODE		0
	#define TEST_DATA_L 	250

	extern short test_setpoint_data[TEST_DATA_L];
	extern short test_filter_data[6][TEST_DATA_L];
	extern int test_read_index;

	void set_next_setpoint();
	void testpid_send_log();

#endif
