#include "mid_timer.h"
#include "hw_encoder.h"
#include "hw_tracing.h"
#include "hw_imu660rb.h"
#include "mid_button.h"
#include "app_sys_mode.h"
#include "app_question_task.h"

unsigned int system_time = 0;
volatile unsigned int tracing_update_count = 0;

typedef enum {
    TASK_DISABLE = 0,
    TASK_ENABLE
} Task_state;

static volatile Task_state task_enable_flag = TASK_ENABLE;

void timer_init(void)
{
    NVIC_ClearPendingIRQ(TIMER_TICK_INST_INT_IRQN);
    NVIC_EnableIRQ(TIMER_TICK_INST_INT_IRQN);
    DL_TimerA_startCounter(TIMER_TICK_INST);
}

void enable_task_interrupt(void)
{
    task_enable_flag = TASK_ENABLE;
}

void disable_task_interrupt(void)
{
    task_enable_flag = TASK_DISABLE;
}

Task_state get_task_status(void)
{
    return task_enable_flag;
}

void Timer_IRQHandler(void)
{
    if (DL_TimerA_getPendingInterrupt(TIMER_TICK_INST) == DL_TIMER_IIDX_ZERO) {
        if (get_functional_mode() == DISTANCE_FUNCTION) {
            encoder_update_continue();
        } else {
            encoder_update_repeat();
        }

        imu660rb_update_20ms();
        get_tracing_data(TRACING_ADDRESS);

        if (q2_time_running) {
            q2_elapsed_20ms++;
        }
        if (q3_time_running) {
            q3_elapsed_20ms++;
        }
        if (q4_time_running) {
            q4_elapsed_20ms++;
        }

        if (get_task_status() == TASK_ENABLE) {
            flex_button_scan();
        }
    }
}
