#include "app_key_task.h"
#include "app_sys_mode.h"

//??????????????uint8_t key_1_flag = 0;
uint8_t key_1_flag = 0;
uint8_t key_2_flag = 0;
uint8_t key_3_flag = 0;
uint8_t key_4_flag = 0;
uint8_t key_5_flag = 0;
uint8_t key_6_flag = 0;




void btn_up_cb(flex_button_t *btn)
{ 
    switch (btn->event)
    {
        case FLEX_BTN_PRESS_CLICK://?????? 
        {
            key_1_flag = 1;          
            break;
        }
        case FLEX_BTN_PRESS_LONG_HOLD://????????? 
        {
            event_manager(&system_status, LONG_PRESS_ADD_START_EVENT);
            break;
        }
           

        case FLEX_BTN_PRESS_LONG_HOLD_UP://??????????????
        {
            event_manager(&system_status, LONG_PRESS_END_EVENT);
            break;
        }
            
        default:break;
    }
}

void btn_left_cb(flex_button_t *btn)
{
    switch (btn->event)
    {
        case FLEX_BTN_PRESS_CLICK://??????
        {
            key_2_flag = 1;
            break;
        }
            
        default:break;
    }
}

void btn_right_cb(flex_button_t *btn)
{
    switch (btn->event)
    {
        case FLEX_BTN_PRESS_CLICK://??????
        {
            key_3_flag = 1;
            break;
        }
            
        case FLEX_BTN_PRESS_LONG_START://??????????            break;

        default:break;
    }
}

void btn_down_cb(flex_button_t *btn)
{
    switch (btn->event)
    {
        case FLEX_BTN_PRESS_CLICK://??????   
        {
            key_4_flag = 1;       
            break;
        }

        case FLEX_BTN_PRESS_LONG_HOLD://????????? 
        {
            event_manager(&system_status, LONG_PRESS_SUBTRACT_START_EVENT);
            break;
        }
           
        case FLEX_BTN_PRESS_LONG_HOLD_UP://??????????????
        {
            event_manager(&system_status, LONG_PRESS_END_EVENT);
            break;
        }
            
        default:break;
    }
}

void btn_mid_cb(flex_button_t *btn)
{
    switch (btn->event)
    {
        case FLEX_BTN_PRESS_CLICK://??????       
            break;

        case FLEX_BTN_PRESS_LONG_HOLD://????????? 
            break;

        case FLEX_BTN_PRESS_LONG_HOLD_UP://??????????????
            break;

        default:break;
    }
}

void btn_extra1_cb(flex_button_t *btn)
{
    switch (btn->event)
    {
        case FLEX_BTN_PRESS_CLICK:
        {
            key_5_flag = 1;
            break;
        }
        default:break;
    }
}

void btn_extra2_cb(flex_button_t *btn)
{
    switch (btn->event)
    {
        case FLEX_BTN_PRESS_CLICK:
        {
            key_6_flag = 1;
            break;
        }
        default:break;
    }
}
