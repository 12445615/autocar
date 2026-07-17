#ifndef _APP_ANGLE_CONTROL_H_
#define _APP_ANGLE_CONTROL_H_

#include "ti_msp_dl_config.h"
#include "mid_pid.h"


#define Car_Angle_Base_Speed 1200

extern PID angle_pid;
extern int angle_pid_pwm, left_pwm, right_pwm;
extern float angle, tp_angle;

void angle_control(float target_angle);
void angle_pid_init(void);

#endif