#ifndef _HW_KEY_H_
#define _HW_KEY_H_

#include "ti_msp_dl_config.h"

typedef struct {
    unsigned int up : 1;
    unsigned int left : 1;
    unsigned int right : 1;
    unsigned int down : 1;
    unsigned int extra1 : 1;
    unsigned int extra2 : 1;
} KEY_STATUS;

KEY_STATUS key_scan(void);

#endif

