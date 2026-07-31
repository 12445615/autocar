#ifndef __HW_VISION_UART_H__
#define __HW_VISION_UART_H__

#include "ti_msp_dl_config.h"
#include <stdbool.h>
#include <stdint.h>

#define GIMBAL_UART_FRAME_HEAD 0xAAU
#define GIMBAL_UART_FRAME_TAIL 0x0DU
#define GIMBAL_UART_MAX_PAYLOAD 16U
#define GIMBAL_UART_COMP_CMD_HEAD 0x55U
#define GIMBAL_UART_COMP_CMD_TAIL 0x50U

typedef struct {
    uint8_t len;
    uint8_t data[GIMBAL_UART_MAX_PAYLOAD];
} GimbalUartFrame;

void gimbal_uart_init(void);
void gimbal_uart_start_receive(void);
void gimbal_uart_send_byte(uint8_t data);
void gimbal_uart_send_bytes(const uint8_t *data, uint8_t len);
void gimbal_uart_send_string(const char *str);
void gimbal_uart_send_line(const char *str);
void gimbal_uart_send_raw_string(const char *str);
void gimbal_uart_send_compensation(uint8_t degree);
void gimbal_uart_send_power_on_test(void);
bool gimbal_uart_read_frame(GimbalUartFrame *out_frame);

/* Compatibility entry for existing main initialization. */
void vision_uart_init(void);

#endif
