#ifndef _HW_ENCODER_H_
#define _HW_ENCODER_H_

#include "ti_msp_dl_config.h"
#include <stdint.h>

extern int odometry_sum;
extern volatile uint32_t encoder_irq_count;
extern volatile uint32_t encoder_left_irq_count;
extern volatile uint32_t encoder_right_irq_count;
extern volatile uint32_t encoder_update_count;
extern volatile uint32_t encoder_raw_pins;

#define Exti_IRQHandler GROUP1_IRQHandler

typedef enum {
    FORWARD,
    REVERSAL
} ENCODER_DIR;

typedef struct {
    volatile long long temp_count;
    int count;
    ENCODER_DIR dir;
} ENCODER_RES;

#define SPEED_ENCODER_VALUE_MAX (-(SPEED_ENCODER_VALUE_MIN))
#define SPEED_ENCODER_VALUE_MID 0
#define SPEED_ENCODER_VALUE_MIN (-100)

#define DISTANCE_ENCODER_VALUE_MAX (-(DISTANCE_ENCODER_VALUE_MIN))
#define DISTANCE_ENCODER_VALUE_MID 0
#define DISTANCE_ENCODER_VALUE_MIN (-360)

void encoder_init(void);
int get_left_encoder(void);
int get_right_encoder(void);
int get_temp_left_encoder(void);
int get_temp_right_encoder(void);
void encoder_update_continue(void);
void encoder_update_repeat(void);

#endif
