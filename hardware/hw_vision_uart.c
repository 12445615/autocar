#include "hw_vision_uart.h"

#define VISION_UART_PAYLOAD_ONE_TARGET_LEN 3U
#define VISION_UART_PAYLOAD_TWO_TARGET_LEN 6U

typedef enum {
    VISION_UART_WAIT_HEAD = 0,
    VISION_UART_READ_PAYLOAD
} VisionUartRxState;

static volatile VisionUartRxState vision_rx_state = VISION_UART_WAIT_HEAD;
static uint8_t vision_payload[VISION_UART_PAYLOAD_TWO_TARGET_LEN];
static volatile uint8_t vision_payload_len = 0;
static volatile bool vision_frame_ready = false;
static VisionUartFrame vision_frame;

volatile uint8_t vision_target_count = 0;
volatile uint8_t vision_number_1 = 0;
volatile uint16_t vision_x_1 = 0;
volatile uint8_t vision_number_2 = 0;
volatile uint16_t vision_x_2 = 0;
volatile uint32_t vision_update_count = 0;

static void vision_uart_reset_parser(void)
{
    vision_rx_state = VISION_UART_WAIT_HEAD;
    vision_payload_len = 0;
}

static void vision_uart_fill_target(VisionUartTarget *target, const uint8_t *payload)
{
    target->number = payload[0];
    target->x = ((uint16_t) payload[1] << 8) | payload[2];
}


static void vision_uart_publish_frame(void)
{
    vision_target_count = vision_frame.count;

    if (vision_frame.count >= 1U) {
        vision_number_1 = vision_frame.target[0].number;
        vision_x_1 = vision_frame.target[0].x;
    } else {
        vision_number_1 = 0U;
        vision_x_1 = 0U;
    }

    if (vision_frame.count >= 2U) {
        vision_number_2 = vision_frame.target[1].number;
        vision_x_2 = vision_frame.target[1].x;
    } else {
        vision_number_2 = 0U;
        vision_x_2 = 0U;
    }

    vision_update_count++;
}
static void vision_uart_parse_payload(void)
{
    if (vision_payload_len == VISION_UART_PAYLOAD_ONE_TARGET_LEN) {
        vision_frame.count = 1U;
        vision_uart_fill_target(&vision_frame.target[0], &vision_payload[0]);
        vision_frame.target[1].number = 0U;
        vision_frame.target[1].x = 0U;
        vision_frame_ready = true;
        vision_uart_publish_frame();
    } else if (vision_payload_len == VISION_UART_PAYLOAD_TWO_TARGET_LEN) {
        vision_frame.count = 2U;
        vision_uart_fill_target(&vision_frame.target[0], &vision_payload[0]);
        vision_uart_fill_target(&vision_frame.target[1], &vision_payload[3]);
        vision_frame_ready = true;
        vision_uart_publish_frame();
    }
}

static void vision_uart_parse_byte(uint8_t data)
{
    if (vision_rx_state == VISION_UART_WAIT_HEAD) {
        if (data == VISION_UART_FRAME_HEAD) {
            vision_payload_len = 0U;
            vision_rx_state = VISION_UART_READ_PAYLOAD;
        }
        return;
    }

    if (data == VISION_UART_FRAME_HEAD) {
        vision_payload_len = 0U;
        return;
    }

    if ((data == VISION_UART_FRAME_TAIL) &&
        ((vision_payload_len == VISION_UART_PAYLOAD_ONE_TARGET_LEN) ||
         (vision_payload_len == VISION_UART_PAYLOAD_TWO_TARGET_LEN))) {
        vision_uart_parse_payload();
        vision_uart_reset_parser();
        return;
    }

    if (vision_payload_len < VISION_UART_PAYLOAD_TWO_TARGET_LEN) {
        vision_payload[vision_payload_len++] = data;
    } else {
        vision_uart_reset_parser();
    }
}

void vision_uart_init(void)
{
    vision_frame_ready = false;
    vision_frame.count = 0U;
    vision_frame.target[0].number = 0U;
    vision_frame.target[0].x = 0U;
    vision_frame.target[1].number = 0U;
    vision_frame.target[1].x = 0U;
    vision_uart_reset_parser();

    DL_UART_Main_enableInterrupt(lora_INST, DL_UART_MAIN_INTERRUPT_RX);
    NVIC_ClearPendingIRQ(lora_INST_INT_IRQN);
    NVIC_EnableIRQ(lora_INST_INT_IRQN);
}

void vision_uart_send_byte(uint8_t data)
{
    while (DL_UART_isBusy(lora_INST)) {
    }
    DL_UART_transmitData(lora_INST, data);
}

void vision_uart_send_bytes(const uint8_t *data, uint16_t len)
{
    uint16_t i;

    if (data == 0) {
        return;
    }

    for (i = 0U; i < len; i++) {
        vision_uart_send_byte(data[i]);
    }
}

void vision_uart_send_string(const char *str)
{
    if (str == 0) {
        return;
    }

    while (*str != '\0') {
        vision_uart_send_byte((uint8_t) *str++);
    }
}

void vision_uart_send_line(const char *str)
{
    vision_uart_send_string(str);
    vision_uart_send_string("\r\n");
}

bool vision_uart_read_frame(VisionUartFrame *out_frame)
{
    if (out_frame == 0 || !vision_frame_ready) {
        return false;
    }

    __disable_irq();
    if (!vision_frame_ready) {
        __enable_irq();
        return false;
    }

    *out_frame = vision_frame;
    vision_frame_ready = false;
    __enable_irq();

    return true;
}

void lora_INST_IRQHandler(void)
{
    switch (DL_UART_getPendingInterrupt(lora_INST)) {
        case DL_UART_IIDX_RX:
            vision_uart_parse_byte(DL_UART_Main_receiveData(lora_INST));
            break;
        default:
            break;
    }
}


