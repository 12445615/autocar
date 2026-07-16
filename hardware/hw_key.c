#include "hw_key.h"

KEY_STATUS key_scan(void)
{
    KEY_STATUS states;

    states.up = DL_GPIO_readPins(KEY_KEY_UP_PORT, KEY_KEY_UP_PIN) ? 1U : 0U;
    states.left =
        DL_GPIO_readPins(KEY_KEY_LEFT_PORT, KEY_KEY_LEFT_PIN) ? 1U : 0U;
    states.right =
        DL_GPIO_readPins(KEY_KEY_RIGHT_PORT, KEY_KEY_RIGHT_PIN) ? 1U : 0U;
    states.down =
        DL_GPIO_readPins(KEY_KEY_DOWN_PORT, KEY_KEY_DOWN_PIN) ? 1U : 0U;
    states.extra1 =
        DL_GPIO_readPins(KEY_KEY_EXTRA1_PORT, KEY_KEY_EXTRA1_PIN) ? 1U : 0U;
    states.extra2 =
        DL_GPIO_readPins(KEY_KEY_EXTRA2_PORT, KEY_KEY_EXTRA2_PIN) ? 1U : 0U;

    return states;
}

