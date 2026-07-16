#ifndef _HW_JY901S_H_
#define _HW_JY901S_H_

#include <stdint.h>
#include "ti_msp_dl_config.h"

#define delay_us(__us)  delay_cycles((CPUCLK_FREQ / 1000000) * (__us))
#define delay_ms(__ms)  delay_cycles((CPUCLK_FREQ / 1000) * (__ms))

extern float target_angle;

typedef struct {
    float x;
    float y;
    float z;
} GYRO_ANGLE_DATA_STRUCT;

extern GYRO_ANGLE_DATA_STRUCT angle_struct;
extern volatile uint32_t jy901s_uart_rx_count;
extern volatile uint32_t jy901s_angle_frame_count;
extern volatile uint32_t jy901s_checksum_error_count;

void jy901s_init(void);
void jy901s_uart_parse_byte(uint8_t data);
float get_angle(void);
float angle_0_360_limit(float angle);

#endif

