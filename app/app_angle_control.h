#ifndef _APP_ANGLE_CONTROL_H_
#define _APP_ANGLE_CONTROL_H_

#include "ti_msp_dl_config.h"


#define Car_Angle_Base_Speed 1200

void angle_control(float target_angle);
void angle_pid_init(void);

#endif