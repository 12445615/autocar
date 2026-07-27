#include "board.h"

int angle_pid_pwm, left_pwm, right_pwm;
float angle, tp_angle;
PID angle_pid;

void angle_pid_init(void)
{
    // 角度走直线 PID：先用 PD，积分为 0，避免陀螺仪零漂导致越积越偏
    // kp 越大修正越猛；kd 越大抑制抖动越明显；maxOut 限制左右轮最大差速修正
    pid_init(&angle_pid, 50, 0, 10, 0, 1600, 0);
    angle_pid.error = 0;
    angle_pid.lastError = 0;
    angle_pid.output = 0;
    angle_pid.change_i = 0;
}

// 角度直线控制：使用 PID 输出作为左右轮差速修正
void angle_control(float target_angle)
{
    tp_angle = get_660angle();
    angle_pid_pwm = (int)pid_gyro_calc(&angle_pid, target_angle, tp_angle);
    angle = angle_pid.error;

    left_pwm = Car_Angle_Base_Speed - angle_pid_pwm;
    right_pwm = Car_Angle_Base_Speed + angle_pid_pwm;

    set_all_motor(left_pwm, right_pwm);
}