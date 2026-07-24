#ifndef __HW_VISION_UART_H__
#define __HW_VISION_UART_H__

#include "ti_msp_dl_config.h"
#include <stdbool.h>
#include <stdint.h>

#define VISION_UART_FRAME_HEAD 0xAAU
#define VISION_UART_FRAME_TAIL 0x0DU
#define VISION_UART_MAX_TARGETS 2U

typedef struct {
    uint8_t number;
    uint16_t x;
} VisionUartTarget;

typedef struct {
    uint8_t count;
    VisionUartTarget target[VISION_UART_MAX_TARGETS];
} VisionUartFrame;

void vision_uart_init(void);
void vision_uart_send_byte(uint8_t data);
void vision_uart_send_bytes(const uint8_t *data, uint16_t len);
void vision_uart_send_string(const char *str);
void vision_uart_send_line(const char *str);
bool vision_uart_read_frame(VisionUartFrame *out_frame);

#endif

