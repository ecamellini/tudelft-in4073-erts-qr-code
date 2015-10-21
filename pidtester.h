#ifndef PIDTESTER_H
#define PIDTESTER_H

	//if TEST_MODE is defined, fake sensor data is used
	#define TEST_MODE
	#define TEST_DATA_L 	250

	#define TEST_MODE_DIV	50

	//RAND_MAX has to be defined for the rand() function
	#define RAND_MAX		20

	extern short test_setpoint_data[TEST_DATA_L];
	extern short test_filter_data[6][TEST_DATA_L];
	extern int test_read_index;

	int pidtest_get_sensor(int);
	void set_next_setpoint();
	void testpid_send_log();

#endif
