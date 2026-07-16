#include "board.h"

#define SPEED_TEST_TARGET 400
#define SPEED_BASE_PWM 1400

static PID left_speed_pid;
static PID right_speed_pid;
static int left_pwm = 0;
static int right_pwm = 0;
static int left_actual_speed = 0;
static int right_actual_speed = 0;
static float gyro_angle = 0.0f;
static uint32_t last_pid_update_count = 0;
static int last_key_pressed = 0;

static void speed_pid_straight_init(void)
{
    pid_init(&left_speed_pid, 3, 0.2f, 0, 300, 700, SPEED_TEST_TARGET);
    pid_init(&right_speed_pid, 3, 0.2f, 0, 300, 700, SPEED_TEST_TARGET);
}

static void speed_pid_straight_run(void)
{
    left_actual_speed = get_left_encoder();
    right_actual_speed = get_right_encoder();

    left_pwm = SPEED_BASE_PWM + (int)pid_calc(&left_speed_pid, SPEED_TEST_TARGET, left_actual_speed);
    right_pwm = SPEED_BASE_PWM + (int)pid_calc(&right_speed_pid, SPEED_TEST_TARGET, right_actual_speed);

    set_all_motor(left_pwm, right_pwm);
}

int main(void)
{
    char buff[100] = {0};

    SYSCFG_DL_init();

    jy901s_init();
    encoder_init();
    stop_motor();
    timer_init();
    user_button_init();
    sys_event_init();

    OLED_Init();
    OLED_Clear();

    State_Machine_init();
    //speed_pid_straight_init();

    while (1)
    {
        system_time++;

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
                break;

            case QUESTION_1:
                Question_Task_1();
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
            char angle_sign;

            gyro_angle = get_angle();
            angle_x10 = (int)((gyro_angle >= 0.0f) ? (gyro_angle * 10.0f + 0.5f) : (gyro_angle * 10.0f - 0.5f));
            angle_sign = (angle_x10 < 0) ? '-' : '+';
            angle_abs_x10 = (angle_x10 < 0) ? -angle_x10 : angle_x10;

            sprintf(buff, "VL=%d  VR=%d    ", left_actual_speed, right_actual_speed);
            OLED_ShowString(0, 0, (uint8_t *)buff, 12, 1);

            sprintf(buff, "A=%c%d.%d deg    ", angle_sign, angle_abs_x10 / 10, angle_abs_x10 % 10);
            OLED_ShowString(0, 16, (uint8_t *)buff, 12, 1);

            sprintf(buff, "S=%d Q=%d PL=%d   ", State_Machine.Main_State, State_Machine.Q2_State, left_pwm);
            OLED_ShowString(0, 32, (uint8_t *)buff, 12, 1);

            int tracing_error = tracing_Digital();
            sprintf(buff, "H:%d%d%d%d%d%d%d%d D=%+03d ",
                    tracing_data_B[0], tracing_data_B[1], tracing_data_B[2], tracing_data_B[3],
                    tracing_data_B[4], tracing_data_B[5], tracing_data_B[6], tracing_data_B[7],
                    tracing_error);
            OLED_ShowString(0, 48, (uint8_t *)buff, 12, 1);

            OLED_Refresh();
        }
    }
}







