#include "hw_remind.h"

void beep_on(void)
{
    DL_GPIO_setPins(REMIND_PORT, REMIND_REMIND_PIN_PIN);
}

void beep_off(void)
{
    DL_GPIO_clearPins(REMIND_PORT, REMIND_REMIND_PIN_PIN);
}

void led_on(void)
{
    DL_GPIO_setPins(LED_PORT, LED_LED_PIN_PIN);
}

void led_off(void)
{
    DL_GPIO_clearPins(LED_PORT, LED_LED_PIN_PIN);
}
