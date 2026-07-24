#include "board.h"

//小状态机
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
//小状态机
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
//调试
extern int why;

//状态机结构体
struct state_machine State_Machine;

//初始化标志位
int q1_first_flag = 0;
int q2_first_flag = 0;
int q3_first_flag = 0;
int q4_first_flag = 0;



//状态机初始化函数
void State_Machine_init(void)
{
	State_Machine.Main_State = STOP_STATE;
	State_Machine.Q1_State = STOP_STATE;
	State_Machine.Q2_State = STOP_STATE;
	State_Machine.Q3_State = STOP_STATE;
	State_Machine.Q4_State = STOP_STATE;
}


//任务1
void Question_Task_1(void)
{
	//任务1初始化 初始化标志位为0进入
	if(q1_first_flag == 0)
	{
		
		//循迹初始化
        tracing_pid_init();
		i=3;
		//响铃
		remind_flag = 1;
		//开始小状态机
		State_Machine.Q1_State = Q1_STATE_2;
		//初始化禁用
		q1_first_flag = 1;
	}
    if(State_Machine.Q1_State == Q1_STATE_1)
    {

		}
	if(State_Machine.Q1_State == Q1_STATE_2)
    {
		if(odometry_sum>=54124)
		{
			//定点转初始化
		gyro_pid_init();
	    stop_motor();
		tracing_pid_init();
		State_Machine.Q1_State = Q1_STATE_3;
		}
		else{
		position_control();
        }
    }

    else if(State_Machine.Q1_State == Q1_STATE_3)
    {
	
		//记录目标角度
		target_angle = -90;

	   	if (get_angle() >= -93 && get_angle() <= -88)
		{
		
			odometry_sum = 0;
			 tracing_pid_init();
			 position_control(); 
			State_Machine.Q1_State = Q1_STATE_4;
		}
		else
		{
			
			gyro_control(200, target_angle);
		}
	}
	 else if(State_Machine.Q1_State == Q1_STATE_4)
    {
		if(odometry_sum>=35124)
		{
        stop_motor();
		gyro_pid_init();
		odometry_sum = 0;
		State_Machine.Q1_State = Q1_STATE_6;
	}
	else{
        position_control();

	}
	}
	else if(State_Machine.Q1_State == Q1_STATE_5)
    {
    //记录目标角度
		target_angle = 0;

	   	if (get_angle() >= -5 && get_angle() <= 4)
		{
		
			odometry_sum = 0;
			 stop_motor();
			 delay_ms(200);
			
			 gyro_pid_init();
			State_Machine.Q1_State = Q1_STATE_7;
		}
		else
		{
			
			gyro_control(200, target_angle);
		}
	}
	else if(State_Machine.Q1_State == Q1_STATE_6)
    {
    //记录目标角度
		target_angle = +90;
    
	   	if (get_angle() >= 86 && get_angle() <= 92)
		{
		   
			odometry_sum = 0;
			 tracing_pid_init();
			 position_control(); 
			State_Machine.Q1_State = Q1_STATE_7;
		}
		else
		{
			 
      gyro_control(200, target_angle);
			
		}
	}
	 else if(State_Machine.Q1_State == Q1_STATE_7)
    {
   if(odometry_sum>=35124)
		{
        stop_motor();
		odometry_sum = 0;
		gyro_pid_init();
		State_Machine.Q1_State = Q1_STATE_8;
	}
	else{
        position_control();

	}
	}
    else if(State_Machine.Q1_State == Q1_STATE_8)
    {
    //记录目标角度
		target_angle = +180;

	   	if (get_angle() >= 175 || get_angle() <= -175)
		{
		
			odometry_sum = 0;
			 tracing_pid_init();
			 position_control(); 
			State_Machine.Q1_State = Q1_STATE_9;
		}
		else
		{
			
			gyro_control(200, target_angle);
		}
	}
      else if(State_Machine.Q1_State == Q1_STATE_9)
    {
      
    if(odometry_sum>=53124)
		{
	    stop_motor();
		}
		else{
		position_control();
        }
	}
	
	else 
    {
		//刹车
	stop_motor();

	//任务1初始化标志位恢复
	q1_first_flag = 0;

	//里程数清零
	odometry_sum = 0;
    State_Machine.Q1_State = STOP_STATE;
	//恢复暂停状态
	State_Machine.Main_State = STOP_STATE;
	}


	

}

	

void Question_Task_2(void)
{
	if(q2_first_flag == 0)
	{
		
		//循迹初始化
        tracing_pid_init();
		i=3;
		//响铃
		remind_flag = 1;
		//开始小状态机
		State_Machine.Q2_State = Q2_STATE_2;
		//初始化禁用
		q2_first_flag = 1;
	}
    if(State_Machine.Q2_State == Q2_STATE_1)
    {

		}
	if(State_Machine.Q2_State == Q2_STATE_2)
    {
		if(odometry_sum>=130124)
		{
			//定点转初始化
		gyro_pid_init();
	    stop_motor();
		tracing_pid_init();
		State_Machine.Q2_State = Q2_STATE_3;
		}
		else{
		position_control();
        }
    }

    else if(State_Machine.Q2_State == Q2_STATE_3)
    {
	
		//记录目标角度
		target_angle = -90;

	   	if (get_angle() >= -93 && get_angle() <= -88)
		{
		
			odometry_sum = 0;
			 tracing_pid_init();
			 position_control(); 
			State_Machine.Q2_State = Q2_STATE_4;
		}
		else
		{
			
			gyro_control(250, target_angle);
		}
	}
	 else if(State_Machine.Q2_State == Q2_STATE_4)
    {
		if(odometry_sum>=35124)
		{
        stop_motor();
		gyro_pid_init();
		odometry_sum = 0;
		State_Machine.Q2_State = Q2_STATE_6;
	}
	else{
        position_control();

	}
	}
	else if(State_Machine.Q2_State == Q2_STATE_5)
    {
    //记录目标角度
		target_angle = 0;

	   	if (get_angle() >= -5 && get_angle() <= 4)
		{
		
			odometry_sum = 0;
			 stop_motor();
			 delay_ms(200);
			
			 gyro_pid_init();
			State_Machine.Q2_State = Q2_STATE_7;
		}
		else
		{
			
			gyro_control(250, target_angle);
		}
	}
	else if(State_Machine.Q2_State == Q2_STATE_6)
    {
    //记录目标角度
		target_angle = +90;
    
	   	if (get_angle() >= 86 && get_angle() <= 92)
		{
		   
			odometry_sum = 0;
			 tracing_pid_init();
			 
			State_Machine.Q2_State = Q2_STATE_7;
		}
		else
		{
			 
      gyro_control(250, target_angle);
			
		}
	}
	 else if(State_Machine.Q2_State == Q2_STATE_7)
    {
   if(odometry_sum>=35124)
		{
        stop_motor();
		odometry_sum = 0;
		gyro_pid_init();
		State_Machine.Q2_State = Q2_STATE_8;
	}
	else{
        position_control();

	}
	}
    else if(State_Machine.Q2_State == Q2_STATE_8)
    {
    //记录目标角度
		target_angle = +180;

	   	if (get_angle() >= 175 || get_angle() <= -175)
		{
		
			odometry_sum = 0;
			 tracing_pid_init();
			State_Machine.Q2_State = Q2_STATE_9;
		}
		else
		{
			
			gyro_control(250, target_angle);
		}
	}
      else if(State_Machine.Q2_State == Q2_STATE_9)
    {
      
    if(odometry_sum>=130124)
		{
	    stop_motor();
		}
		else{
		position_control();
        }
	}
	
	else 
    {
		//刹车
	stop_motor();

	//任务2初始化标志位恢复
	q2_first_flag = 0;

	//里程数清零
	odometry_sum = 0;
    State_Machine.Q2_State = STOP_STATE;
	//恢复暂停状态
	State_Machine.Main_State = STOP_STATE;
	}


	

}
void Question_Task_3(void)
{}
void Question_Task_4(void)
{}
