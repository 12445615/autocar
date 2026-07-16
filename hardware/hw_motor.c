#include "hw_motor.h"

static int clamp_motor_pwm(int value)
{
    if (value > MOTOR_PWM_MAX) {
        return MOTOR_PWM_MAX;
    }
    if (value < -MOTOR_PWM_MAX) {
        return -MOTOR_PWM_MAX;
    }
    return value;
}

static void set_left_direction(int speed)
{
    if (speed > 0) {
        DL_GPIO_clearPins(TB6612_PORT, TB6612_AIN1_PIN);
        DL_GPIO_setPins(TB6612_PORT, TB6612_AIN2_PIN);
    } else if (speed < 0) {
        DL_GPIO_setPins(TB6612_PORT, TB6612_AIN1_PIN);
        DL_GPIO_clearPins(TB6612_PORT, TB6612_AIN2_PIN);
    } else {
        DL_GPIO_setPins(TB6612_PORT, TB6612_AIN1_PIN | TB6612_AIN2_PIN);
    }
}

static void set_right_direction(int speed)
{
    if (speed > 0) {
        DL_GPIO_clearPins(TB6612_PORT, TB6612_BIN1_PIN);
        DL_GPIO_setPins(TB6612_PORT, TB6612_BIN2_PIN);
    } else if (speed < 0) {
        DL_GPIO_setPins(TB6612_PORT, TB6612_BIN1_PIN);
        DL_GPIO_clearPins(TB6612_PORT, TB6612_BIN2_PIN);
    } else {
        DL_GPIO_setPins(TB6612_PORT, TB6612_BIN1_PIN | TB6612_BIN2_PIN);
    }
}

void set_all_motor(int left_speed, int right_speed)
{
    left_speed = clamp_motor_pwm(left_speed);
    right_speed = clamp_motor_pwm(right_speed);

    set_left_direction(left_speed);
    set_right_direction(right_speed);

    if (left_speed < 0) {
        left_speed = -left_speed;
    }
    if (right_speed < 0) {
        right_speed = -right_speed;
    }

    DL_TimerA_setCaptureCompareValue(
        PWM_MOTOR_INST, (uint32_t) left_speed, GPIO_PWM_MOTOR_C1_IDX);
    DL_TimerA_setCaptureCompareValue(
        PWM_MOTOR_INST, (uint32_t) right_speed, GPIO_PWM_MOTOR_C0_IDX);
}

void stop_motor(void)
{
    set_all_motor(0, 0);
}
