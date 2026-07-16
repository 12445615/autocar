#include "hw_jy901s.h"
#include <stdint.h>

float target_angle = 0.0f;
GYRO_ANGLE_DATA_STRUCT angle_struct = {0.0f, 0.0f, 0.0f};

volatile uint32_t jy901s_uart_rx_count = 0;
volatile uint32_t jy901s_angle_frame_count = 0;
volatile uint32_t jy901s_checksum_error_count = 0;

static int16_t jy901s_make_i16(uint8_t low, uint8_t high)
{
    return (int16_t)(((uint16_t)high << 8) | (uint16_t)low);
}

static float jy901s_raw_to_angle(int16_t raw)
{
    return ((float)raw) / 32768.0f * 180.0f;
}

static uint8_t jy901s_checksum(const uint8_t *frame)
{
    uint8_t sum = 0;
    for (uint8_t i = 0; i < 10; i++) {
        sum = (uint8_t)(sum + frame[i]);
    }
    return sum;
}

static void jy901s_handle_frame(const uint8_t *frame)
{
    if (frame[1] != 0x53) {
        return;
    }

    int16_t roll_raw  = jy901s_make_i16(frame[2], frame[3]);
    int16_t pitch_raw = jy901s_make_i16(frame[4], frame[5]);
    int16_t yaw_raw   = jy901s_make_i16(frame[6], frame[7]);

    angle_struct.x = jy901s_raw_to_angle(roll_raw);
    angle_struct.y = jy901s_raw_to_angle(pitch_raw);
    angle_struct.z = jy901s_raw_to_angle(yaw_raw);
    jy901s_angle_frame_count++;
}

void jy901s_uart_parse_byte(uint8_t data)
{
    static uint8_t rx_frame[11];
    static uint8_t rx_index = 0;

    jy901s_uart_rx_count++;

    if (rx_index == 0) {
        if (data != 0x55) {
            return;
        }
        rx_frame[rx_index++] = data;
        return;
    }

    rx_frame[rx_index++] = data;

    if (rx_index < 11) {
        return;
    }

    if (jy901s_checksum(rx_frame) == rx_frame[10]) {
        jy901s_handle_frame(rx_frame);
    } else {
        jy901s_checksum_error_count++;
    }

    rx_index = 0;
}

void jy901s_init(void)
{
    angle_struct.x = 0.0f;
    angle_struct.y = 0.0f;
    angle_struct.z = 0.0f;
    jy901s_uart_rx_count = 0;
    jy901s_angle_frame_count = 0;
    jy901s_checksum_error_count = 0;

#ifdef Tuoluoyi_INST_INT_IRQN
    NVIC_ClearPendingIRQ(Tuoluoyi_INST_INT_IRQN);
    NVIC_EnableIRQ(Tuoluoyi_INST_INT_IRQN);
#endif
}

float angle_0_360_limit(float angle)
{
    if (angle <= 0.0f) {
        angle = -angle;
    } else {
        angle = 360.0f - angle;
    }
    return angle;
}

float get_angle(void)
{
    return angle_struct.z;
}

void Tuoluoyi_INST_IRQHandler(void)
{
    switch (DL_UART_getPendingInterrupt(Tuoluoyi_INST)) {
        case DL_UART_IIDX_RX:
            jy901s_uart_parse_byte(DL_UART_Main_receiveData(Tuoluoyi_INST));
            break;
        default:
            break;
    }
}
