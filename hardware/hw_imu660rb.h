#ifndef __HW_IMU660RB_H__
#define __HW_IMU660RB_H__

#include "ti_msp_dl_config.h"
#include <stdbool.h>
#include <stdint.h>

#define IMU660RB_OK     (0U)
#define IMU660RB_ERROR  (1U)

extern volatile int16_t imu660rb_acc_x;
extern volatile int16_t imu660rb_acc_y;
extern volatile int16_t imu660rb_acc_z;
extern volatile int16_t imu660rb_gyro_x;
extern volatile int16_t imu660rb_gyro_y;
extern volatile int16_t imu660rb_gyro_z;
extern volatile uint32_t imu660rb_update_count;
extern volatile uint8_t imu660rb_online;

uint8_t imu660rb_init(void);
uint8_t imu660rb_read_id(void);
uint8_t imu660rb_get_acc(void);
uint8_t imu660rb_get_gyro(void);
float imu660rb_acc_transition(int16_t acc_value);
float imu660rb_gyro_transition(int16_t gyro_value);
void imu660rb_calibrate_gyro_z(void);
void imu660rb_update(float dt_sec);
void imu660rb_update_20ms(void);
void imu660rb_zero_yaw(void);
float get_660angle(void);
float imu660rb_get_gyro_z_dps(void);

#endif
