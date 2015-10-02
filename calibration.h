#ifndef CALIBRATION_H
#define CALIBRATION_H

extern short sensor_offsets[6];

void calibrate();
void print_offsets();
bool is_calibrated();
#endif
