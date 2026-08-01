#include "board.h"
#include "mid_speed_ramp.h"

//???????
#define  Q1_STATE_1   1
#define  Q1_STATE_2   2
#define  Q1_STATE_3   3
#define  Q1_STATE_4   4
#define  Q1_STATE_5   5
#define  Q1_STATE_6   6
#define  Q1_STATE_7   7
#define  Q1_STATE_8   8
#define  Q1_STATE_9   9
#define  Q1_STATE_10   10
#define  Q1_STATE_11   11
//???????
#define  Q2_STATE_1   1
#define  Q2_STATE_2   2
#define  Q2_STATE_3   3
#define  Q2_STATE_4   4
#define  Q2_STATE_5   5
#define  Q2_STATE_6   6
#define  Q2_STATE_7   7
#define  Q2_STATE_8   8
#define  Q2_STATE_9   9
#define  Q2_STATE_10   10
#define  Q2_STATE_11   11
#define Q2_RAMP_STEP_PWM 9
#define Q3_STATE_RAMP_UP 1
#define Q3_STATE_CRUISE 2
#define Q3_STATE_RAMP_DOWN 3
#define Q3_CRUISE_BASE_PWM 1800
#define Q3_RAMP_STEP_PWM 8
#define Q3_DECEL_START_ODOMETRY 60124
#define Q3_GIMBAL_TRIGGER_ODOMETRY 58000
#define Q3_GIMBAL_COMP_DEGREE 4U
#define Q4_STATE_RAMP_UP 1
#define Q4_STATE_CRUISE 2
#define Q4_STATE_RAMP_DOWN 3
#define Q4_CRUISE_BASE_PWM 1700
#define Q4_RAMP_STEP_PWM 8
#define Q4_DECEL_START_ODOMETRY 450124
#define Q4_GIMBAL_TRIGGER_ODOMETRY 448124
#define Q4_GIMBAL_COMP_DEGREE 4U
//????
extern int why;

//????????
struct state_machine State_Machine;

//???????????
int q1_first_flag = 0;
int q2_first_flag = 0;
int q3_first_flag = 0;
int q4_first_flag = 0;

volatile unsigned int q2_elapsed_20ms = 0;
volatile unsigned int q2_total_time_ms = 0;
volatile unsigned char q2_time_running = 0;
volatile unsigned char q2_time_finished = 0;
volatile unsigned int q3_elapsed_20ms = 0;
volatile unsigned int q3_total_time_ms = 0;
volatile unsigned char q3_time_running = 0;
volatile unsigned char q3_time_finished = 0;
volatile unsigned int q4_elapsed_20ms = 0;
volatile unsigned int q4_total_time_ms = 0;
volatile unsigned char q4_time_running = 0;
volatile unsigned char q4_time_finished = 0;

static int q2_base_pwm = 0;
static uint32_t q2_last_ramp_update_count = 0;
static int q3_base_pwm = 0;
static uint32_t q3_last_ramp_update_count = 0;
static unsigned char q3_gimbal_comp_sent = 0;
static int q4_base_pwm = 0;
static uint32_t q4_last_ramp_update_count = 0;
static unsigned char q4_gimbal_comp_sent = 0;


//?????????????
static void q3_try_send_gimbal_compensation(void)
{
	if(q3_gimbal_comp_sent == 0U && odometry_sum >= Q3_GIMBAL_TRIGGER_ODOMETRY)
	{
		gimbal_uart_send_compensation(Q3_GIMBAL_COMP_DEGREE);
		q3_gimbal_comp_sent = 1U;
	}
}

static void q4_try_send_gimbal_compensation(void)
{
	if(q4_gimbal_comp_sent == 0U && odometry_sum >= Q4_GIMBAL_TRIGGER_ODOMETRY)
	{
		gimbal_uart_send_compensation(Q4_GIMBAL_COMP_DEGREE);
		q4_gimbal_comp_sent = 1U;
	}
}

void State_Machine_init(void)
{
	State_Machine.Main_State = STOP_STATE;
	State_Machine.Q1_State = STOP_STATE;
	State_Machine.Q2_State = STOP_STATE;
	State_Machine.Q3_State = STOP_STATE;
	State_Machine.Q4_State = STOP_STATE;
}


//????1
void Question_Task_1(void)
{


	

}

	

void Question_Task_2(void)
{
	unsigned int elapsed_updates;

	// Task 2 init
	if(q2_first_flag == 0)
	{
		tracing_pid_init();
		i = 3;
		remind_flag = 1;
		odometry_sum = 0;
		q2_elapsed_20ms = 0;
		q2_total_time_ms = 0;
		q2_time_running = 1;
		q2_time_finished = 0;
		q2_base_pwm = Car_Base_Speed;
		q2_last_ramp_update_count = encoder_update_count;
		State_Machine.Q2_State = Q2_STATE_1;
		q2_first_flag = 1;
	}

	elapsed_updates = (unsigned int)(
		encoder_update_count - q2_last_ramp_update_count);

	if(State_Machine.Q2_State == Q2_STATE_1)
	{
		if(odometry_sum >= 430124)
		{
			q2_base_pwm = Car_Base_Speed;
			q2_last_ramp_update_count = encoder_update_count;
			State_Machine.Q2_State = Q2_STATE_2;
		}
		else
		{
			position_control();
		}
	}
	else if(State_Machine.Q2_State == Q2_STATE_2)
	{
		if(elapsed_updates > 0U)
		{
			q2_base_pwm = speed_ramp_advance(q2_base_pwm, 0, Q2_RAMP_STEP_PWM, elapsed_updates);
			q2_last_ramp_update_count = encoder_update_count;
		}

		if(q2_base_pwm > 0)
		{
			position_control_with_base_speed(q2_base_pwm);
		}
		else
		{
			stop_motor();
			q2_time_running = 0;
			q2_total_time_ms = q2_elapsed_20ms * 20;
			q2_time_finished = 1;
			q2_first_flag = 0;
			odometry_sum = 0;
			State_Machine.Q2_State = STOP_STATE;
			State_Machine.Main_State = STOP_STATE;
		}
	}
	else
	{
		stop_motor();
		q2_time_running = 0;
		q2_first_flag = 0;
		odometry_sum = 0;
		State_Machine.Q2_State = STOP_STATE;
		State_Machine.Main_State = STOP_STATE;
	}
}

void Question_Task_3(void)
{
	unsigned int elapsed_updates;

	if(q3_first_flag == 0)
	{
		gimbal_uart_send_compensation(1U);
		tracing_pid_init();
		i = 3;
		remind_flag = 1;
		odometry_sum = 0;
		q3_elapsed_20ms = 0;
		q3_total_time_ms = 0;
		q3_time_running = 1;
		q3_time_finished = 0;
		q3_base_pwm = 0;
		q3_last_ramp_update_count = encoder_update_count;
		q3_gimbal_comp_sent = 0U;
		State_Machine.Q3_State = Q3_STATE_RAMP_UP;
		q3_first_flag = 1;
	}

	elapsed_updates = (unsigned int)(
		encoder_update_count - q3_last_ramp_update_count);

	if(State_Machine.Q3_State == Q3_STATE_RAMP_UP)
	{
		if(elapsed_updates > 0U)
		{
			q3_base_pwm = speed_ramp_advance(q3_base_pwm, Q3_CRUISE_BASE_PWM, Q3_RAMP_STEP_PWM, elapsed_updates);
			q3_last_ramp_update_count = encoder_update_count;
		}

		position_control_with_base_speed(q3_base_pwm);
		if(q3_base_pwm >= Q3_CRUISE_BASE_PWM)
		{
			State_Machine.Q3_State = Q3_STATE_CRUISE;
		}
	}
	else if(State_Machine.Q3_State == Q3_STATE_CRUISE)
	{
		q3_try_send_gimbal_compensation();
		position_control_with_base_speed(q3_base_pwm);
		if(odometry_sum >= Q3_DECEL_START_ODOMETRY)
		{
			q3_last_ramp_update_count = encoder_update_count;
			State_Machine.Q3_State = Q3_STATE_RAMP_DOWN;
		}
	}
	else if(State_Machine.Q3_State == Q3_STATE_RAMP_DOWN)
	{
		if(elapsed_updates > 0U)
		{
			q3_base_pwm = speed_ramp_advance(q3_base_pwm, 0, Q3_RAMP_STEP_PWM, elapsed_updates);
			q3_last_ramp_update_count = encoder_update_count;
		}

		if(q3_base_pwm > 0)
		{
			position_control_with_base_speed(q3_base_pwm);
		}
		else
		{
			stop_motor();
			q3_time_running = 0;
			q3_total_time_ms = q3_elapsed_20ms * 20;
			q3_time_finished = 1;
			q3_first_flag = 0;
			q3_gimbal_comp_sent = 0U;
			odometry_sum = 0;
			State_Machine.Q3_State = STOP_STATE;
			State_Machine.Main_State = STOP_STATE;
		}
	}
	else
	{
		stop_motor();
		q3_time_running = 0;
		q3_first_flag = 0;
		q3_gimbal_comp_sent = 0U;
		odometry_sum = 0;
		State_Machine.Q3_State = STOP_STATE;
		State_Machine.Main_State = STOP_STATE;
	}
}

void Question_Task_4(void)
{
	unsigned int elapsed_updates;

	if(q4_first_flag == 0)
	{
		gimbal_uart_send_compensation(1U);
		tracing_pid_init();
		i = 3;
		remind_flag = 1;
		odometry_sum = 0;
		q4_elapsed_20ms = 0;
		q4_total_time_ms = 0;
		q4_time_running = 1;
		q4_time_finished = 0;
		q4_base_pwm = 0;
		q4_last_ramp_update_count = encoder_update_count;
		q4_gimbal_comp_sent = 0U;
		State_Machine.Q4_State = Q4_STATE_RAMP_UP;
		q4_first_flag = 1;
	}

	elapsed_updates = (unsigned int)(
		encoder_update_count - q4_last_ramp_update_count);

	if(State_Machine.Q4_State == Q4_STATE_RAMP_UP)
	{
		if(elapsed_updates > 0U)
		{
			q4_base_pwm = speed_ramp_advance(q4_base_pwm, Q4_CRUISE_BASE_PWM, Q4_RAMP_STEP_PWM, elapsed_updates);
			q4_last_ramp_update_count = encoder_update_count;
		}

		position_control_with_base_speed(q4_base_pwm);
		if(q4_base_pwm >= Q4_CRUISE_BASE_PWM)
		{
			State_Machine.Q4_State = Q4_STATE_CRUISE;
		}
	}
	else if(State_Machine.Q4_State == Q4_STATE_CRUISE)
	{
		q4_try_send_gimbal_compensation();
		position_control_with_base_speed(q4_base_pwm);
		if(odometry_sum >= Q4_DECEL_START_ODOMETRY)
		{
			q4_last_ramp_update_count = encoder_update_count;
			State_Machine.Q4_State = Q4_STATE_RAMP_DOWN;
		}
	}
	else if(State_Machine.Q4_State == Q4_STATE_RAMP_DOWN)
	{
		if(elapsed_updates > 0U)
		{
			q4_base_pwm = speed_ramp_advance(q4_base_pwm, 0, Q4_RAMP_STEP_PWM, elapsed_updates);
			q4_last_ramp_update_count = encoder_update_count;
		}

		if(q4_base_pwm > 0)
		{
			position_control_with_base_speed(q4_base_pwm);
		}
		else
		{
			stop_motor();
			q4_time_running = 0;
			q4_total_time_ms = q4_elapsed_20ms * 20;
			q4_time_finished = 1;
			q4_first_flag = 0;
			q4_gimbal_comp_sent = 0U;
			odometry_sum = 0;
			State_Machine.Q4_State = STOP_STATE;
			State_Machine.Main_State = STOP_STATE;
		}
	}
	else
	{
		stop_motor();
		q4_time_running = 0;
		q4_first_flag = 0;
		q4_gimbal_comp_sent = 0U;
		odometry_sum = 0;
		State_Machine.Q4_State = STOP_STATE;
		State_Machine.Main_State = STOP_STATE;
	}
}
