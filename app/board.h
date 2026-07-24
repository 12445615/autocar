//鑺墖澶存枃浠?
#ifndef	__BOARD_H__
#define __BOARD_H__
#endif

#include "ti_msp_dl_config.h" //TI搴?
#include <stdio.h>//printf鍑芥暟搴?

//纭欢灞?
#include "hw_jy901s.h"//闄€铻轰华
#include "hw_imu660rb.h"//IMU660RB陀螺仪
// #include "hw_lcd.h"//LCD
// #include "hw_ble.h"//钃濈墮妯″潡
#include "hw_motor.h"//鐢垫満
#include "hw_encoder.h"//缂栫爜鍣?
#include "hw_tracing.h"//寰抗妯″潡
#include "hw_oled.h"//OLED
#include "hw_remind.h"//澹板厜妯″潡
#include "hw_key.h"//鎸夐敭妯″潡
#include "hw_vision_uart.h"//视觉串口

//涓棿灞?
#include "mid_timer.h"//瀹氭椂鍣?
#include "mid_button.h"//鎸夐敭搴擄紙娑堟姈锛?
#include "mid_remind.h"//婊寸瓟瀹氭椂鍣ㄨЕ鍙戠殑澹板厜浠诲姟
#include "mid_pid.h"//浣嶇疆寮弍id璁＄畻
#include "mid_incremental_pid.h"//澧為噺寮弍id璁＄畻

//搴旂敤灞?
#include "app_key_task.h"//鎸夐敭浠诲姟
#include "app_question_task.h"//浠诲姟鐘舵€佹満
#include "app_position_pid.h"//寰抗pid
#include "app_angle_control.h"//瑙掑害pid
#include "app_speed_pid.h"//瀹氶€焢id
#include "app_distance_pid.h"//瀹氳窛pid
#include "app_gyro_pid.h"//瀹氱偣杞琾id
#include "app_sys_mode.h"//pid璋冭妭鐘舵€佹満
#include "app_ui.h"//pid璋冭妭ui鐣岄潰
extern volatile uint8_t vision_target_count;
extern volatile uint8_t vision_number_1;
extern volatile uint16_t vision_x_1;
extern volatile uint8_t vision_number_2;
extern volatile uint16_t vision_x_2;
extern volatile uint32_t vision_update_count;


