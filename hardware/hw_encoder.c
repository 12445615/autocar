#include "hw_encoder.h"

static ENCODER_RES left_motor_encoder;
static ENCODER_RES right_motor_encoder;

int odometry_sum = 0;
volatile uint32_t encoder_irq_count = 0;
volatile uint32_t encoder_left_irq_count = 0;
volatile uint32_t encoder_right_irq_count = 0;
volatile uint32_t encoder_update_count = 0;
volatile uint32_t encoder_raw_pins = 0;

void encoder_init(void)
{
    DL_GPIO_clearInterruptStatus(
        ENCODER_PORT, ENCODER_E1A_PIN | ENCODER_E2A_PIN);
    NVIC_ClearPendingIRQ(ENCODER_INT_IRQN);
    NVIC_EnableIRQ(ENCODER_INT_IRQN);
}

int get_left_encoder(void)
{
    return left_motor_encoder.count;
}

int get_right_encoder(void)
{
    return right_motor_encoder.count;
}

int get_temp_left_encoder(void)
{
    return left_motor_encoder.temp_count;
}

int get_temp_right_encoder(void)
{
    return right_motor_encoder.temp_count;
}

void encoder_update_repeat(void)
{
    encoder_update_count++;

    left_motor_encoder.count = left_motor_encoder.temp_count;
    right_motor_encoder.count = right_motor_encoder.temp_count;

    left_motor_encoder.dir =
        (left_motor_encoder.count > 0) ? FORWARD : REVERSAL;
    right_motor_encoder.dir =
        (right_motor_encoder.count > 0) ? FORWARD : REVERSAL;

    left_motor_encoder.temp_count = 0;
    right_motor_encoder.temp_count = 0;
    odometry_sum += left_motor_encoder.count;
}

void encoder_update_continue(void)
{
    encoder_update_count++;

    left_motor_encoder.count += left_motor_encoder.temp_count;
    right_motor_encoder.count += right_motor_encoder.temp_count;

    left_motor_encoder.dir =
        (left_motor_encoder.count > 0) ? FORWARD : REVERSAL;
    right_motor_encoder.dir =
        (right_motor_encoder.count > 0) ? FORWARD : REVERSAL;

    left_motor_encoder.temp_count = 0;
    right_motor_encoder.temp_count = 0;
}

void Exti_IRQHandler(void)
{
    uint32_t status = DL_GPIO_getEnabledInterruptStatus(
        ENCODER_PORT, ENCODER_E1A_PIN | ENCODER_E2A_PIN);

    encoder_irq_count++;
    encoder_raw_pins = DL_GPIO_readPins(
        ENCODER_PORT, ENCODER_E1A_PIN | ENCODER_E1B_PIN | ENCODER_E2A_PIN | ENCODER_E2B_PIN);

    if ((status & ENCODER_E1A_PIN) != 0U) {
        encoder_left_irq_count++;
        if (DL_GPIO_readPins(ENCODER_PORT, ENCODER_E1B_PIN) == 0U) {
            left_motor_encoder.temp_count++;
        } else {
            left_motor_encoder.temp_count--;
        }
    }

    if ((status & ENCODER_E2A_PIN) != 0U) {
        encoder_right_irq_count++;
        if (DL_GPIO_readPins(ENCODER_PORT, ENCODER_E2B_PIN) == 0U) {
            right_motor_encoder.temp_count--;
        } else {
            right_motor_encoder.temp_count++;
        }
    }

    DL_GPIO_clearInterruptStatus(
        ENCODER_PORT, ENCODER_E1A_PIN | ENCODER_E2A_PIN);
}

