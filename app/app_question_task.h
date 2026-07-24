#ifndef __APP_QUESTION_TASK_H
#define __APP_QUESTION_TASK_H
#include "ti_msp_dl_config.h"

//任务设定  所有任务
#define  STOP_STATE   0
#define  QUESTION_1   1
#define  QUESTION_2   2
#define  QUESTION_3   3
#define  QUESTION_4   4

//任务状态机结构体 每一题的哪一个步骤  小状态定义放到了.c里面
struct state_machine   //小m
{
    int Main_State;
	int Q1_State;
	int Q2_State;
	int Q3_State;
	int Q4_State;
};

extern struct state_machine State_Machine;


void State_Machine_init(void);
void Question_Task_1(void);
void Question_Task_2(void);
void Question_Task_3(void);
void Question_Task_4(void);

#endif