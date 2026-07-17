#ifndef	__MID_TIMER_H__
#define __MID_TIMER_H__

#include "ti_msp_dl_config.h"

#define Timer_IRQHandler    TIMER_TICK_INST_IRQHandler

extern unsigned int system_time;//轮询系统时间（不一定准确）
extern volatile unsigned int tracing_update_count;

void enable_task_interrupt(void);
void disable_task_interrupt(void);
void timer_init(void);
void Timer_IRQHandler(void);

#endif
