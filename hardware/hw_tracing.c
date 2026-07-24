#include "hw_tracing.h"

uint8_t tracing_data_O;//现在循迹得到的数字  全白是255
char tracing_data_B[8];
volatile uint8_t H0, H1, H2, H3, H4, H5, H6, H7;

static const uint32_t tracing_pins[8] = {
    huidu_PIN_0_PIN,  /* PB1  */
    huidu_PIN_1_PIN,  /* PB2  */
    huidu_PIN_2_PIN,  /* PB3  */
    huidu_PIN_3_PIN,  /* PB4  */
    huidu_PIN_4_PIN,  /* PB5  */
    huidu_PIN_5_PIN,  /* PB6  */
    huidu_PIN_6_PIN,  /* PB12 */
    huidu_PIN_7_PIN,  /* PB13 */
};

#define TRACING_ALL_PINS (huidu_PIN_0_PIN | huidu_PIN_1_PIN | \
                          huidu_PIN_2_PIN | huidu_PIN_3_PIN | \
                          huidu_PIN_4_PIN | huidu_PIN_5_PIN | \
                          huidu_PIN_6_PIN | huidu_PIN_7_PIN)

/*
 * Read the 8-channel digital tracing module directly from GPIOB.
 * tracing_data_B[x] keeps the real GPIO level:
 *   1 = high level, 0 = low level.
 * The original upper-level logic treats low level as black line:
 *   if (!tracing_data_B[x]) ...
 */
int get_tracing_data(uint8_t dev_addr)
{
    (void)dev_addr;

    uint32_t raw = DL_GPIO_readPins(huidu_PORT, TRACING_ALL_PINS);

    tracing_data_O = 0;
    for (int i = 0; i < 8; i++) {
        tracing_data_B[i] = ((raw & tracing_pins[i]) != 0U) ? 1 : 0;
        if (tracing_data_B[i]) {
            tracing_data_O |= (uint8_t)(1U << i);
        }
    }

    H0 = tracing_data_B[0];
    H1 = tracing_data_B[1];
    H2 = tracing_data_B[2];
    H3 = tracing_data_B[3];
    H4 = tracing_data_B[4];
    H5 = tracing_data_B[5];
    H6 = tracing_data_B[6];
    H7 = tracing_data_B[7];

    return 0;
}

/* Keep the old API: split tracing_data_O into tracing_data_B[]. */
void O_TO_B(void)
{
    for (int i = 0; i < 8; i++) {
        tracing_data_B[i] = (tracing_data_O >> i) & 1U;
    }

    H0 = tracing_data_B[0];
    H1 = tracing_data_B[1];
    H2 = tracing_data_B[2];
    H3 = tracing_data_B[3];
    H4 = tracing_data_B[4];
    H5 = tracing_data_B[5];
    H6 = tracing_data_B[6];
    H7 = tracing_data_B[7];
}

/*
 * Return line position error for PID.
 * Assumption inherited from the old code:
 *   black line = low level = 0
 *   white/no line = high level = 1
 */
int tracing_Digital(void)
{
    /* GPIO values are refreshed periodically in Timer_IRQHandler(). */

    if (!tracing_data_B[7]) return 9;
    if (!tracing_data_B[0]) return -9;

    if (!tracing_data_B[6]) return 7;
    if (!tracing_data_B[1]) return -7;

    if (!tracing_data_B[5]) return 5;
    if (!tracing_data_B[2]) return -5;

    if (!tracing_data_B[4] && !tracing_data_B[3]) return 0;
    if (!tracing_data_B[4]) return 3;
    if (!tracing_data_B[3]) return -3;

    return 0;
}

/* Compatibility stubs: old hardware used I2C, current module is 8 GPIO inputs. */
uint8_t i2c_scan(void)
{
    return 0;
}

int pingtracing(uint8_t dev_addr)
{
    (void)dev_addr;
    return 0;
}

