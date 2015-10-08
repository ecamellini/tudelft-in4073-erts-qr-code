#include "main.h"
#include "Scheduler.h"
#include "engines.h"
#include "uart.h"
#include "debug.h"
#include "filter.h"
#include "calibration.h"

int main() {
	calibration_init();
	filter_init();
	uart_init();
	Engines_init();

	// start the fireworks
	ENABLE_INTERRUPT(INTERRUPT_GLOBAL);
	debug_printf("Communication established!");

	startProgram();

	DISABLE_INTERRUPT(INTERRUPT_GLOBAL);
	return 0;
}
