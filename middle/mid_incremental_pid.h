#ifndef _MID_INCREMENTAL_PID_H
#define _MID_INCREMENTAL_PID_H

#include "ti_msp_dl_config.h"


int Velocity_L(int TargetVelocity, int CurrentVelocity);
int Velocity_R(int TargetVelocity, int CurrentVelocity);
#endif