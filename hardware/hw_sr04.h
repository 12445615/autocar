#ifndef HW_SR04_H
#define HW_SR04_H

#include <stdbool.h>
#include <stdint.h>

#include "ti_msp_dl_config.h"

#define SR04_CAPTURE_IRQHandler SR04_CAPTURE_INST_IRQHandler

void sr04_init(void);
void sr04_process(uint32_t tick_20ms);
bool sr04_get_distance_cm(float *distance_cm);
void SR04_CAPTURE_IRQHandler(void);

#endif
