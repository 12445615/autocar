#include "hw_sr04.h"

#include "hw_sr04_logic.h"

#define SR04_TRIGGER_INTERVAL_TICKS 10U
#define SR04_ECHO_TIMEOUT_TICKS 2U
#define SR04_TRIGGER_PULSE_US 15U

static volatile Sr04CaptureState capture_state;

static uint32_t trigger_tick;
static bool waiting_for_echo;
static Sr04Filter distance_filter;

static void sr04_drain_pending_interrupts(void)
{
    while ((uint32_t) DL_TimerG_getPendingInterrupt(
               SR04_CAPTURE_INST) != 0U) {
    }
    NVIC_ClearPendingIRQ(SR04_CAPTURE_INST_INT_IRQN);
}

static void sr04_reset_capture_state(void)
{
    NVIC_DisableIRQ(SR04_CAPTURE_INST_INT_IRQN);
    sr04_capture_disarm(&capture_state);
    sr04_drain_pending_interrupts();
    NVIC_EnableIRQ(SR04_CAPTURE_INST_INT_IRQN);
}

static void sr04_arm_capture(void)
{
    NVIC_DisableIRQ(SR04_CAPTURE_INST_INT_IRQN);
    sr04_capture_disarm(&capture_state);
    sr04_drain_pending_interrupts();
    sr04_capture_arm(&capture_state);
    NVIC_EnableIRQ(SR04_CAPTURE_INST_INT_IRQN);
}

static void sr04_trigger(uint32_t tick_20ms)
{
    sr04_arm_capture();
    DL_GPIO_setPins(SR04_PORT, SR04_TRIG_PIN);
    delay_cycles(
        (CPUCLK_FREQ / 1000000U) * SR04_TRIGGER_PULSE_US);
    DL_GPIO_clearPins(SR04_PORT, SR04_TRIG_PIN);

    trigger_tick = tick_20ms;
    waiting_for_echo = true;
}

void sr04_init(void)
{
    sr04_capture_state_init(&capture_state);
    trigger_tick = 0U;
    waiting_for_echo = false;
    sr04_filter_init(&distance_filter);

    DL_GPIO_clearPins(SR04_PORT, SR04_TRIG_PIN);
    DL_TimerG_setCoreHaltBehavior(
        SR04_CAPTURE_INST, DL_TIMER_CORE_HALT_IMMEDIATE);
    sr04_drain_pending_interrupts();
    NVIC_EnableIRQ(SR04_CAPTURE_INST_INT_IRQN);
    DL_TimerG_startCounter(SR04_CAPTURE_INST);
}

static bool sr04_take_capture(uint32_t *rise, uint32_t *fall)
{
    bool ready;

    NVIC_DisableIRQ(SR04_CAPTURE_INST_INT_IRQN);
    ready = sr04_capture_take(&capture_state, rise, fall);
    NVIC_EnableIRQ(SR04_CAPTURE_INST_INT_IRQN);

    return ready;
}

void sr04_process(uint32_t tick_20ms)
{
    uint32_t rise;
    uint32_t fall;
    uint32_t elapsed;

    if (sr04_take_capture(&rise, &fall)) {
        uint32_t capture_ticks = sr04_capture_delta_ticks(
            rise, fall, SR04_CAPTURE_INST_LOAD_VALUE + 1U);
        float distance_cm = sr04_ticks_to_cm(capture_ticks);

        waiting_for_echo = false;
        if (!sr04_filter_add(
                &distance_filter, distance_cm, &distance_cm)) {
            sr04_filter_invalidate(&distance_filter);
        }
    }

    elapsed = tick_20ms - trigger_tick;
    if (waiting_for_echo && elapsed >= SR04_ECHO_TIMEOUT_TICKS) {
        waiting_for_echo = false;
        sr04_reset_capture_state();
        sr04_filter_invalidate(&distance_filter);
    }

    if (!waiting_for_echo && elapsed >= SR04_TRIGGER_INTERVAL_TICKS) {
        sr04_trigger(tick_20ms);
    }
}

bool sr04_get_distance_cm(float *distance_cm)
{
    return sr04_filter_get(&distance_filter, distance_cm);
}

void SR04_CAPTURE_IRQHandler(void)
{
    switch (DL_TimerG_getPendingInterrupt(SR04_CAPTURE_INST)) {
        case DL_TIMERG_IIDX_CC0_UP:
            sr04_capture_on_rise(&capture_state,
                DL_TimerG_getCaptureCompareValue(
                    SR04_CAPTURE_INST, DL_TIMER_CC_0_INDEX));
            break;

        case DL_TIMERG_IIDX_CC1_UP:
            sr04_capture_on_fall(&capture_state,
                DL_TimerG_getCaptureCompareValue(
                    SR04_CAPTURE_INST, DL_TIMER_CC_1_INDEX));
            break;

        default:
            break;
    }
}
