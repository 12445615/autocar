#include "board.h"

#define SPEED_TEST_TARGET 800
#define SPEED_BASE_PWM 1400

static PID straight_left_speed_pid;
static PID straight_right_speed_pid;
static PID straight_angle_pid;

static int straight_left_speed_pwm = 0;
static int straight_right_speed_pwm = 0;
static int straight_left_actual_speed = 0;
static int straight_right_actual_speed = 0;
static int straight_angle_pid_pwm = 0;
static int straight_left_pwm = 0;
static int straight_right_pwm = 0;

static float gyro_angle = 0.0f;
static float straight_current_angle = 0.0f;
static float straight_target_angle = 0.0f;
static float straight_angle_error = 0.0f;

static uint32_t last_pid_update_count = 0;
static int last_key_pressed = 0;

//调试使用
int why;
int straight_speed_target = SPEED_TEST_TARGET;
int straight_stopping = 0;

static void speed_angle_straight_init(void)
{
    straight_speed_target = SPEED_TEST_TARGET;
    straight_stopping = 0;

    pid_init(&straight_left_speed_pid, 3.0f, 0.0f, 1.0f, 300, 700, straight_speed_target);
    pid_init(&straight_right_speed_pid, 3.0f, 0.2f, 1.0f, 300, 700, straight_speed_target);
    pid_init(&straight_angle_pid, 80.0f, 0.0f, 20.0f, 0, 1400, 0);

    straight_target_angle = get_angle();
    straight_angle_pid.error = 0.0f;
    straight_angle_pid.lastError = 0.0f;
    straight_angle_pid.output = 0.0f;
    straight_angle_pid.change_i = 0.0f;
}

static void speed_angle_straight_run(void)
{
    if (last_pid_update_count == encoder_update_count) {
        return;
    }
    last_pid_update_count = encoder_update_count;

    if (odometry_sum >= 77746) {
        straight_stopping = 1;
    }

    if (straight_stopping) {
        if (straight_speed_target > 50) {
            straight_speed_target -= 25;   // 每20ms降25
        } else {
            straight_speed_target = SPEED_TEST_TARGET;
            straight_stopping = 0;
            odometry_sum = 0;
            stop_motor();
            State_Machine.Main_State = STOP_STATE;
            return;
        }
    }

    straight_left_actual_speed = get_left_encoder();
    straight_right_actual_speed = get_right_encoder();

    straight_left_speed_pwm = SPEED_BASE_PWM + (int)pid_calc(&straight_left_speed_pid, straight_speed_target, straight_left_actual_speed)-25 ;
    straight_right_speed_pwm = SPEED_BASE_PWM + (int)pid_calc(&straight_right_speed_pid, straight_speed_target, straight_right_actual_speed)+25 ;

    straight_current_angle = get_angle();
    straight_angle_pid_pwm = (int)pid_gyro_calc(&straight_angle_pid, straight_target_angle, straight_current_angle);
    straight_angle_error = straight_angle_pid.error;

    straight_left_pwm = straight_left_speed_pwm - straight_angle_pid_pwm;
    straight_right_pwm = straight_right_speed_pwm + straight_angle_pid_pwm;

    set_all_motor(straight_left_pwm, straight_right_pwm);
}

int main(void)
  {
    char buff[100] = {0};

    SYSCFG_DL_init();

    jy901s_init();
    imu660rb_init();
    encoder_init();
    vision_uart_init();
    stop_motor();
    timer_init();
    user_button_init();
    sys_event_init();

    OLED_Init();
    OLED_Clear();

    State_Machine_init();
    speed_angle_straight_init();

    while (1)
    {  
        system_time++;
       //vision_uart_send_line("123");
        if(key_1_flag)
        {
            remind_flag = 1;
            State_Machine.Main_State = QUESTION_1;
            last_key_pressed = 1;
            key_1_flag = 0;
        }
        if(key_2_flag)
        {
            remind_flag = 1;
            State_Machine.Main_State = QUESTION_2;
            last_key_pressed = 2;
            key_2_flag = 0;
        }
        if(key_3_flag)
        {
            remind_flag = 1;
            State_Machine.Main_State = QUESTION_3;
            last_key_pressed = 3;
            key_3_flag = 0;
        }
        if(key_4_flag)
        {
            remind_flag = 1;
            State_Machine.Main_State = QUESTION_4;
            last_key_pressed = 4;
            key_4_flag = 0;
        }

        switch(State_Machine.Main_State)
        {
            case STOP_STATE:
                stop_motor();
                //speed_angle_straight_run();
                break;

            case QUESTION_1:
                Question_Task_1();
               // speed_angle_straight_run();
                break;

            case QUESTION_2:
                Question_Task_2();
                break;

            case QUESTION_3:
                Question_Task_3();
                break;

            case QUESTION_4:
                Question_Task_4();
                break;

            default:
                break;
        }

        if(system_time % 50 == 0)
        {
            int angle_x10;
            int angle_abs_x10;
            int imu660_angle_x10;
            int imu660_angle_abs_x10;
            int error_x10;
            int display_angle_pwm = 0;
            float display_angle_error = 0.0f;
            float imu660_display_angle = 0.0f;
            char angle_sign;
            char imu660_angle_sign;
            char error_sign;
            int display_q_state = 0;
            unsigned int display_time_ms = 0;

            gyro_angle = get_angle();
            imu660_display_angle = get_660angle();
            display_angle_error = straight_angle_error;
            display_angle_pwm = straight_angle_pid_pwm;
            angle_x10 = (int)((gyro_angle >= 0.0f) ? (gyro_angle * 10.0f + 0.5f) : (gyro_angle * 10.0f - 0.5f));
            imu660_angle_x10 = (int)((imu660_display_angle >= 0.0f) ? (imu660_display_angle * 10.0f + 0.5f) : (imu660_display_angle * 10.0f - 0.5f));
            error_x10 = (int)((display_angle_error >= 0.0f) ? (display_angle_error * 10.0f + 0.5f) : (display_angle_error * 10.0f - 0.5f));
            angle_sign = (angle_x10 < 0) ? '-' : '+';
            imu660_angle_sign = (imu660_angle_x10 < 0) ? '-' : '+';
            error_sign = (error_x10 < 0) ? '-' : '+';
            angle_abs_x10 = (angle_x10 < 0) ? -angle_x10 : angle_x10;
            imu660_angle_abs_x10 = (imu660_angle_x10 < 0) ? -imu660_angle_x10 : imu660_angle_x10;
            if (State_Machine.Main_State == QUESTION_1)
                display_q_state = State_Machine.Q1_State;
            else if (State_Machine.Main_State == QUESTION_2)
                display_q_state = State_Machine.Q2_State;
            else if (State_Machine.Main_State == QUESTION_3)
                display_q_state = State_Machine.Q3_State;
            else if (State_Machine.Main_State == QUESTION_4)
                display_q_state = State_Machine.Q4_State;
            sprintf(buff, "AG=%c%d.%d 6=%c%d.%d ",
                    angle_sign, angle_abs_x10 / 10,
                    angle_abs_x10 % 10,
                    imu660_angle_sign, imu660_angle_abs_x10 / 10,
                    imu660_angle_abs_x10 % 10);
            OLED_ShowString(0, 0, (uint8_t *)buff, 12, 1);

            sprintf(buff, "GRAY=%03u 0x%02X", tracing_data_O, tracing_data_O);
            OLED_ShowString(0, 16, (uint8_t *)buff, 12, 1);

            OLED_Binary(0, 32, tracing_data_O, 16, 1);

            if (State_Machine.Main_State == QUESTION_2) {
                display_time_ms = q2_time_finished ? q2_total_time_ms : (q2_elapsed_20ms * 20);
            } else if (State_Machine.Main_State == QUESTION_3) {
                display_time_ms = q3_time_finished ? q3_total_time_ms : (q3_elapsed_20ms * 20);
            } else if (State_Machine.Main_State == QUESTION_4) {
                display_time_ms = q4_time_finished ? q4_total_time_ms : (q4_elapsed_20ms * 20);
            } else if (q4_time_finished) {
                display_time_ms = q4_total_time_ms;
            } else if (q3_time_finished) {
                display_time_ms = q3_total_time_ms;
            } else if (q2_time_finished) {
                display_time_ms = q2_total_time_ms;
            }

            sprintf(buff, "T=%05ums S=%dQ=%d", display_time_ms, State_Machine.Main_State, display_q_state);
            OLED_ShowString(0, 48, (uint8_t *)buff, 12, 1);

            OLED_Refresh();
        }
    }
}













