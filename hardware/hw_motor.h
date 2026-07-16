#ifndef _HW_MOTOR_H_
#define _HW_MOTOR_H_

#include "ti_msp_dl_config.h"

#define MOTOR_PWM_MAX 5000

void set_all_motor(int left_speed, int right_speed);
void stop_motor(void);

#endif
