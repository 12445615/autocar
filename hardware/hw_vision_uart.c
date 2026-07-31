#include "hw_vision_uart.h"

#include <stdbool.h>
#include <stdint.h>

#define GIMBAL_UART_RX_MAX_LEN GIMBAL_UART_MAX_PAYLOAD

typedef enum {
    GIMBAL_UART_WAIT_HEAD = 0,
    GIMBAL_UART_WAIT_LEN,
    GIMBAL_UART_READ_PAYLOAD,
    GIMBAL_UART_WAIT_TAIL
} GimbalUartRxState;

static volatile GimbalUartRxState gimbal_rx_state = GIMBAL_UART_WAIT_HEAD;
static uint8_t gimbal_rx_payload[GIMBAL_UART_RX_MAX_LEN];
static volatile uint8_t gimbal_rx_len = 0U;
static volatile uint8_t gimbal_rx_index = 0U;
static volatile bool gimbal_frame_ready = false;
static GimbalUartFrame gimbal_frame;

static void gimbal_uart_reset_parser(void)
{
    gimbal_rx_state = GIMBAL_UART_WAIT_HEAD;
    gimbal_rx_len = 0U;
    gimbal_rx_index = 0U;
}

static void gimbal_uart_clear_frame(void)
{
    uint8_t i;

    gimbal_frame.len = 0U;
    for (i = 0U; i < GIMBAL_UART_MAX_PAYLOAD; ++i) {
        gimbal_frame.data[i] = 0U;
    }
    gimbal_frame_ready = false;
}

static void gimbal_uart_publish_frame(void)
{
    uint8_t i;

    gimbal_frame.len = gimbal_rx_len;
    for (i = 0U; i < gimbal_rx_len; ++i) {
        gimbal_frame.data[i] = gimbal_rx_payload[i];
    }
    gimbal_frame_ready = true;
}

static void gimbal_uart_parse_byte(uint8_t data)
{
    switch (gimbal_rx_state) {
        case GIMBAL_UART_WAIT_HEAD:
            if (data == GIMBAL_UART_FRAME_HEAD) {
                gimbal_uart_reset_parser();
                gimbal_rx_state = GIMBAL_UART_WAIT_LEN;
            }
            break;

        case GIMBAL_UART_WAIT_LEN:
            if ((data == 0U) || (data > GIMBAL_UART_MAX_PAYLOAD)) {
                gimbal_uart_reset_parser();
                break;
            }
            gimbal_rx_len = data;
            gimbal_rx_index = 0U;
            gimbal_rx_state = GIMBAL_UART_READ_PAYLOAD;
            break;

        case GIMBAL_UART_READ_PAYLOAD:
            gimbal_rx_payload[gimbal_rx_index++] = data;
            if (gimbal_rx_index >= gimbal_rx_len) {
                gimbal_rx_state = GIMBAL_UART_WAIT_TAIL;
            }
            break;

        case GIMBAL_UART_WAIT_TAIL:
            if (data == GIMBAL_UART_FRAME_TAIL) {
                gimbal_uart_publish_frame();
            }
            gimbal_uart_reset_parser();
            break;

        default:
            gimbal_uart_reset_parser();
            break;
    }
}

void gimbal_uart_init(void)
{
    gimbal_uart_clear_frame();
    gimbal_uart_reset_parser();
}

void gimbal_uart_start_receive(void)
{
    DL_UART_Main_enableInterrupt(lora_INST, DL_UART_MAIN_INTERRUPT_RX);
    NVIC_ClearPendingIRQ(lora_INST_INT_IRQN);
    NVIC_EnableIRQ(lora_INST_INT_IRQN);
}

void gimbal_uart_send_byte(uint8_t data)
{
    uint32_t timeout = 100000U;

    while (DL_UART_isBusy(lora_INST) && timeout > 0U) {
        timeout--;
    }

    if (timeout > 0U) {
        DL_UART_transmitData(lora_INST, data);
    }
}

void gimbal_uart_send_bytes(const uint8_t *data, uint8_t len)
{
    uint8_t i;

    if ((data == 0) || (len == 0U) || (len > GIMBAL_UART_MAX_PAYLOAD)) {
        return;
    }

    gimbal_uart_send_byte(GIMBAL_UART_FRAME_HEAD);
    gimbal_uart_send_byte(len);
    for (i = 0U; i < len; ++i) {
        gimbal_uart_send_byte(data[i]);
    }
    gimbal_uart_send_byte(GIMBAL_UART_FRAME_TAIL);
}

void gimbal_uart_send_string(const char *str)
{
    uint8_t len = 0U;
    uint8_t payload[GIMBAL_UART_MAX_PAYLOAD];

    if (str == 0) {
        return;
    }

    while ((*str != '\0') && (len < GIMBAL_UART_MAX_PAYLOAD)) {
        payload[len++] = (uint8_t)*str++;
    }

    gimbal_uart_send_bytes(payload, len);
}

void gimbal_uart_send_line(const char *str)
{
    gimbal_uart_send_string(str);
    gimbal_uart_send_bytes((const uint8_t *)"\r\n", 2U);
}

void gimbal_uart_send_raw_string(const char *str)
{
    if (str == 0) {
        return;
    }

    while (*str != '\0') {
        gimbal_uart_send_byte((uint8_t)*str++);
    }
}

void gimbal_uart_send_compensation(uint8_t degree)
{
    gimbal_uart_send_byte(GIMBAL_UART_COMP_CMD_HEAD);
    gimbal_uart_send_byte(degree);
    gimbal_uart_send_byte(GIMBAL_UART_COMP_CMD_TAIL);
}

void gimbal_uart_send_power_on_test(void)
{
    gimbal_uart_send_raw_string("ok\r\n");
}

bool gimbal_uart_read_frame(GimbalUartFrame *out_frame)
{
    if ((out_frame == 0) || !gimbal_frame_ready) {
        return false;
    }

    __disable_irq();
    if (!gimbal_frame_ready) {
        __enable_irq();
        return false;
    }

    *out_frame = gimbal_frame;
    gimbal_frame_ready = false;
    __enable_irq();

    return true;
}

void vision_uart_init(void)
{
    gimbal_uart_init();
}

void lora_INST_IRQHandler(void)
{
    switch (DL_UART_getPendingInterrupt(lora_INST)) {
        case DL_UART_IIDX_RX:
            gimbal_uart_parse_byte(DL_UART_Main_receiveData(lora_INST));
            break;
        default:
            break;
    }
}
