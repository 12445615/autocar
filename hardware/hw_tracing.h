#ifndef _HW_TRACING_H_
#define _HW_TRACING_H_

#include <stdint.h>
#include "ti_msp_dl_config.h"

#define TRACING_ADDRESS 0x98

extern uint8_t tracing_data_O;
extern char tracing_data_B[8];
extern volatile uint8_t H0, H1, H2, H3, H4, H5, H6, H7;

uint8_t i2c_scan(void);
int get_tracing_data(uint8_t dev_addr);
int tracing_Digital(void);
void O_TO_B(void);
int pingtracing(uint8_t dev_addr);

#endif
