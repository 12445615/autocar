/*
 * Copyright (c) 2023, Texas Instruments Incorporated - http://www.ti.com
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/*
 *  ============ ti_msp_dl_config.h =============
 *  Configured MSPM0 DriverLib module declarations
 *
 *  DO NOT EDIT - This file is generated for the MSPM0G350X
 *  by the SysConfig tool.
 */
#ifndef ti_msp_dl_config_h
#define ti_msp_dl_config_h

#define CONFIG_MSPM0G350X
#define CONFIG_MSPM0G3507

#if defined(__ti_version__) || defined(__TI_COMPILER_VERSION__)
#define SYSCONFIG_WEAK __attribute__((weak))
#elif defined(__IAR_SYSTEMS_ICC__)
#define SYSCONFIG_WEAK __weak
#elif defined(__GNUC__)
#define SYSCONFIG_WEAK __attribute__((weak))
#endif

#include <ti/devices/msp/msp.h>
#include <ti/driverlib/driverlib.h>
#include <ti/driverlib/m0p/dl_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 *  ======== SYSCFG_DL_init ========
 *  Perform all required MSP DL initialization
 *
 *  This function should be called once at a point before any use of
 *  MSP DL.
 */


/* clang-format off */

#define POWER_STARTUP_DELAY                                                (16)


#define GPIO_HFXT_PORT                                                     GPIOA
#define GPIO_HFXIN_PIN                                             DL_GPIO_PIN_5
#define GPIO_HFXIN_IOMUX                                         (IOMUX_PINCM10)
#define GPIO_HFXOUT_PIN                                            DL_GPIO_PIN_6
#define GPIO_HFXOUT_IOMUX                                        (IOMUX_PINCM11)
#define CPUCLK_FREQ                                                     80000000



/* Defines for PWM_MOTOR */
#define PWM_MOTOR_INST                                                     TIMA1
#define PWM_MOTOR_INST_IRQHandler                               TIMA1_IRQHandler
#define PWM_MOTOR_INST_INT_IRQN                                 (TIMA1_INT_IRQn)
#define PWM_MOTOR_INST_CLK_FREQ                                         80000000
/* GPIO defines for channel 0 */
#define GPIO_PWM_MOTOR_C0_PORT                                             GPIOA
#define GPIO_PWM_MOTOR_C0_PIN                                     DL_GPIO_PIN_17
#define GPIO_PWM_MOTOR_C0_IOMUX                                  (IOMUX_PINCM39)
#define GPIO_PWM_MOTOR_C0_IOMUX_FUNC                 IOMUX_PINCM39_PF_TIMA1_CCP0
#define GPIO_PWM_MOTOR_C0_IDX                                DL_TIMER_CC_0_INDEX
/* GPIO defines for channel 1 */
#define GPIO_PWM_MOTOR_C1_PORT                                             GPIOA
#define GPIO_PWM_MOTOR_C1_PIN                                     DL_GPIO_PIN_16
#define GPIO_PWM_MOTOR_C1_IOMUX                                  (IOMUX_PINCM38)
#define GPIO_PWM_MOTOR_C1_IOMUX_FUNC                 IOMUX_PINCM38_PF_TIMA1_CCP1
#define GPIO_PWM_MOTOR_C1_IDX                                DL_TIMER_CC_1_INDEX



/* Defines for TIMER_TICK */
#define TIMER_TICK_INST                                                  (TIMA0)
#define TIMER_TICK_INST_IRQHandler                              TIMA0_IRQHandler
#define TIMER_TICK_INST_INT_IRQN                                (TIMA0_INT_IRQn)
#define TIMER_TICK_INST_LOAD_VALUE                                      (19999U)




/* Defines for I2C_0 */
#define I2C_0_INST                                                          I2C1
#define I2C_0_INST_IRQHandler                                    I2C1_IRQHandler
#define I2C_0_INST_INT_IRQN                                        I2C1_INT_IRQn
#define GPIO_I2C_0_SDA_PORT                                                GPIOB
#define GPIO_I2C_0_SDA_PIN                                         DL_GPIO_PIN_3
#define GPIO_I2C_0_IOMUX_SDA                                     (IOMUX_PINCM16)
#define GPIO_I2C_0_IOMUX_SDA_FUNC                      IOMUX_PINCM16_PF_I2C1_SDA
#define GPIO_I2C_0_SCL_PORT                                                GPIOB
#define GPIO_I2C_0_SCL_PIN                                         DL_GPIO_PIN_2
#define GPIO_I2C_0_IOMUX_SCL                                     (IOMUX_PINCM15)
#define GPIO_I2C_0_IOMUX_SCL_FUNC                      IOMUX_PINCM15_PF_I2C1_SCL


/* Defines for Tuoluoyi */
#define Tuoluoyi_INST                                                      UART2
#define Tuoluoyi_INST_FREQUENCY                                         40000000
#define Tuoluoyi_INST_IRQHandler                                UART2_IRQHandler
#define Tuoluoyi_INST_INT_IRQN                                    UART2_INT_IRQn
#define GPIO_Tuoluoyi_RX_PORT                                              GPIOB
#define GPIO_Tuoluoyi_TX_PORT                                              GPIOB
#define GPIO_Tuoluoyi_RX_PIN                                      DL_GPIO_PIN_16
#define GPIO_Tuoluoyi_TX_PIN                                      DL_GPIO_PIN_15
#define GPIO_Tuoluoyi_IOMUX_RX                                   (IOMUX_PINCM33)
#define GPIO_Tuoluoyi_IOMUX_TX                                   (IOMUX_PINCM32)
#define GPIO_Tuoluoyi_IOMUX_RX_FUNC                    IOMUX_PINCM33_PF_UART2_RX
#define GPIO_Tuoluoyi_IOMUX_TX_FUNC                    IOMUX_PINCM32_PF_UART2_TX
#define Tuoluoyi_BAUD_RATE                                                (9600)
#define Tuoluoyi_IBRD_40_MHZ_9600_BAUD                                     (260)
#define Tuoluoyi_FBRD_40_MHZ_9600_BAUD                                      (27)
/* Defines for lora */
#define lora_INST                                                          UART1
#define lora_INST_FREQUENCY                                             40000000
#define lora_INST_IRQHandler                                    UART1_IRQHandler
#define lora_INST_INT_IRQN                                        UART1_INT_IRQn
#define GPIO_lora_RX_PORT                                                  GPIOB
#define GPIO_lora_TX_PORT                                                  GPIOB
#define GPIO_lora_RX_PIN                                           DL_GPIO_PIN_5
#define GPIO_lora_TX_PIN                                           DL_GPIO_PIN_4
#define GPIO_lora_IOMUX_RX                                       (IOMUX_PINCM18)
#define GPIO_lora_IOMUX_TX                                       (IOMUX_PINCM17)
#define GPIO_lora_IOMUX_RX_FUNC                        IOMUX_PINCM18_PF_UART1_RX
#define GPIO_lora_IOMUX_TX_FUNC                        IOMUX_PINCM17_PF_UART1_TX
#define lora_BAUD_RATE                                                  (115200)
#define lora_IBRD_40_MHZ_115200_BAUD                                        (21)
#define lora_FBRD_40_MHZ_115200_BAUD                                        (45)




/* Defines for SPI_OLED */
#define SPI_OLED_INST                                                      SPI1
#define SPI_OLED_INST_IRQHandler                                SPI1_IRQHandler
#define SPI_OLED_INST_INT_IRQN                                    SPI1_INT_IRQn
#define GPIO_SPI_OLED_PICO_PORT                                           GPIOB
#define GPIO_SPI_OLED_PICO_PIN                                    DL_GPIO_PIN_8
#define GPIO_SPI_OLED_IOMUX_PICO                                (IOMUX_PINCM25)
#define GPIO_SPI_OLED_IOMUX_PICO_FUNC                IOMUX_PINCM25_PF_SPI1_PICO
#define GPIO_SPI_OLED_POCI_PORT                                           GPIOB
#define GPIO_SPI_OLED_POCI_PIN                                    DL_GPIO_PIN_7
#define GPIO_SPI_OLED_IOMUX_POCI                                (IOMUX_PINCM24)
#define GPIO_SPI_OLED_IOMUX_POCI_FUNC                IOMUX_PINCM24_PF_SPI1_POCI
/* GPIO configuration for SPI_OLED */
#define GPIO_SPI_OLED_SCLK_PORT                                           GPIOB
#define GPIO_SPI_OLED_SCLK_PIN                                    DL_GPIO_PIN_9
#define GPIO_SPI_OLED_IOMUX_SCLK                                (IOMUX_PINCM26)
#define GPIO_SPI_OLED_IOMUX_SCLK_FUNC                IOMUX_PINCM26_PF_SPI1_SCLK



/* Port definition for Pin Group LED */
#define LED_PORT                                                         (GPIOB)

/* Defines for LED_PIN: GPIOB.22 with pinCMx 50 on package pin 21 */
#define LED_LED_PIN_PIN                                         (DL_GPIO_PIN_22)
#define LED_LED_PIN_IOMUX                                        (IOMUX_PINCM50)
/* Port definition for Pin Group REMIND */
#define REMIND_PORT                                                      (GPIOB)

/* Defines for REMIND_PIN: GPIOB.17 with pinCMx 43 on package pin 14 */
#define REMIND_REMIND_PIN_PIN                                   (DL_GPIO_PIN_17)
#define REMIND_REMIND_PIN_IOMUX                                  (IOMUX_PINCM43)
/* Port definition for Pin Group TRACKING_IIC */
#define TRACKING_IIC_PORT                                                (GPIOA)

/* Defines for SCL: GPIOA.0 with pinCMx 1 on package pin 33 */
#define TRACKING_IIC_SCL_PIN                                     (DL_GPIO_PIN_0)
#define TRACKING_IIC_SCL_IOMUX                                    (IOMUX_PINCM1)
/* Defines for SDA: GPIOA.1 with pinCMx 2 on package pin 34 */
#define TRACKING_IIC_SDA_PIN                                     (DL_GPIO_PIN_1)
#define TRACKING_IIC_SDA_IOMUX                                    (IOMUX_PINCM2)
/* Port definition for Pin Group ENCODER */
#define ENCODER_PORT                                                     (GPIOA)

/* Defines for E1A: GPIOA.27 with pinCMx 60 on package pin 31 */
// pins affected by this interrupt request:["E1A","E2A"]
#define ENCODER_INT_IRQN                                        (GPIOA_INT_IRQn)
#define ENCODER_INT_IIDX                        (DL_INTERRUPT_GROUP1_IIDX_GPIOA)
#define ENCODER_E1A_IIDX                                    (DL_GPIO_IIDX_DIO27)
#define ENCODER_E1A_PIN                                         (DL_GPIO_PIN_27)
#define ENCODER_E1A_IOMUX                                        (IOMUX_PINCM60)
/* Defines for E1B: GPIOA.26 with pinCMx 59 on package pin 30 */
#define ENCODER_E1B_PIN                                         (DL_GPIO_PIN_26)
#define ENCODER_E1B_IOMUX                                        (IOMUX_PINCM59)
/* Defines for E2A: GPIOA.31 with pinCMx 6 on package pin 39 */
#define ENCODER_E2A_IIDX                                    (DL_GPIO_IIDX_DIO31)
#define ENCODER_E2A_PIN                                         (DL_GPIO_PIN_31)
#define ENCODER_E2A_IOMUX                                         (IOMUX_PINCM6)
/* Defines for E2B: GPIOA.28 with pinCMx 3 on package pin 35 */
#define ENCODER_E2B_PIN                                         (DL_GPIO_PIN_28)
#define ENCODER_E2B_IOMUX                                         (IOMUX_PINCM3)
/* Defines for KEY_UP: GPIOB.24 with pinCMx 52 on package pin 23 */
#define KEY_KEY_UP_PORT                                                  (GPIOB)
#define KEY_KEY_UP_PIN                                          (DL_GPIO_PIN_24)
#define KEY_KEY_UP_IOMUX                                         (IOMUX_PINCM52)
/* Defines for KEY_LEFT: GPIOB.25 with pinCMx 56 on package pin 27 */
#define KEY_KEY_LEFT_PORT                                                (GPIOB)
#define KEY_KEY_LEFT_PIN                                        (DL_GPIO_PIN_25)
#define KEY_KEY_LEFT_IOMUX                                       (IOMUX_PINCM56)
/* Defines for KEY_RIGHT: GPIOA.25 with pinCMx 55 on package pin 26 */
#define KEY_KEY_RIGHT_PORT                                               (GPIOA)
#define KEY_KEY_RIGHT_PIN                                       (DL_GPIO_PIN_25)
#define KEY_KEY_RIGHT_IOMUX                                      (IOMUX_PINCM55)
/* Defines for KEY_DOWN: GPIOA.24 with pinCMx 54 on package pin 25 */
#define KEY_KEY_DOWN_PORT                                                (GPIOA)
#define KEY_KEY_DOWN_PIN                                        (DL_GPIO_PIN_24)
#define KEY_KEY_DOWN_IOMUX                                       (IOMUX_PINCM54)
/* Defines for KEY_EXTRA1: GPIOB.18 with pinCMx 44 on package pin 15 */
#define KEY_KEY_EXTRA1_PORT                                              (GPIOB)
#define KEY_KEY_EXTRA1_PIN                                      (DL_GPIO_PIN_18)
#define KEY_KEY_EXTRA1_IOMUX                                     (IOMUX_PINCM44)
/* Defines for KEY_EXTRA2: GPIOB.19 with pinCMx 45 on package pin 16 */
#define KEY_KEY_EXTRA2_PORT                                              (GPIOB)
#define KEY_KEY_EXTRA2_PIN                                      (DL_GPIO_PIN_19)
#define KEY_KEY_EXTRA2_IOMUX                                     (IOMUX_PINCM45)
/* Port definition for Pin Group TB6612 */
#define TB6612_PORT                                                      (GPIOA)

/* Defines for AIN1: GPIOA.14 with pinCMx 36 on package pin 7 */
#define TB6612_AIN1_PIN                                         (DL_GPIO_PIN_14)
#define TB6612_AIN1_IOMUX                                        (IOMUX_PINCM36)
/* Defines for AIN2: GPIOA.15 with pinCMx 37 on package pin 8 */
#define TB6612_AIN2_PIN                                         (DL_GPIO_PIN_15)
#define TB6612_AIN2_IOMUX                                        (IOMUX_PINCM37)
/* Defines for BIN1: GPIOA.12 with pinCMx 34 on package pin 5 */
#define TB6612_BIN1_PIN                                         (DL_GPIO_PIN_12)
#define TB6612_BIN1_IOMUX                                        (IOMUX_PINCM34)
/* Defines for BIN2: GPIOA.13 with pinCMx 35 on package pin 6 */
#define TB6612_BIN2_PIN                                         (DL_GPIO_PIN_13)
#define TB6612_BIN2_IOMUX                                        (IOMUX_PINCM35)
/* Port definition for Pin Group OLED */
#define OLED_PORT                                                        (GPIOB)

/* Defines for RES: GPIOB.10 with pinCMx 27 on package pin 62 */
#define OLED_RES_PIN                                            (DL_GPIO_PIN_10)
#define OLED_RES_IOMUX                                           (IOMUX_PINCM27)
/* Defines for DC: GPIOB.11 with pinCMx 28 on package pin 63 */
#define OLED_DC_PIN                                             (DL_GPIO_PIN_11)
#define OLED_DC_IOMUX                                            (IOMUX_PINCM28)
/* Defines for CS: GPIOB.14 with pinCMx 31 on package pin 2 */
#define OLED_CS_PIN                                             (DL_GPIO_PIN_14)
#define OLED_CS_IOMUX                                            (IOMUX_PINCM31)
/* Port definition for Pin Group huidu */
#define huidu_PORT                                                       (GPIOB)

/* Defines for PIN_0: GPIOB.1 with pinCMx 13 on package pin 48 */
#define huidu_PIN_0_PIN                                          (DL_GPIO_PIN_1)
#define huidu_PIN_0_IOMUX                                        (IOMUX_PINCM13)
/* Defines for PIN_1: GPIOB.26 with pinCMx 57 on package pin 28 */
#define huidu_PIN_1_PIN                                         (DL_GPIO_PIN_26)
#define huidu_PIN_1_IOMUX                                        (IOMUX_PINCM57)
/* Defines for PIN_2: GPIOB.0 with pinCMx 12 on package pin 47 */
#define huidu_PIN_2_PIN                                          (DL_GPIO_PIN_0)
#define huidu_PIN_2_IOMUX                                        (IOMUX_PINCM12)
/* Defines for PIN_3: GPIOB.21 with pinCMx 49 on package pin 20 */
#define huidu_PIN_3_PIN                                         (DL_GPIO_PIN_21)
#define huidu_PIN_3_IOMUX                                        (IOMUX_PINCM49)
/* Defines for PIN_4: GPIOB.27 with pinCMx 58 on package pin 29 */
#define huidu_PIN_4_PIN                                         (DL_GPIO_PIN_27)
#define huidu_PIN_4_IOMUX                                        (IOMUX_PINCM58)
/* Defines for PIN_5: GPIOB.6 with pinCMx 23 on package pin 58 */
#define huidu_PIN_5_PIN                                          (DL_GPIO_PIN_6)
#define huidu_PIN_5_IOMUX                                        (IOMUX_PINCM23)
/* Defines for PIN_6: GPIOB.12 with pinCMx 29 on package pin 64 */
#define huidu_PIN_6_PIN                                         (DL_GPIO_PIN_12)
#define huidu_PIN_6_IOMUX                                        (IOMUX_PINCM29)
/* Defines for PIN_7: GPIOB.13 with pinCMx 30 on package pin 1 */
#define huidu_PIN_7_PIN                                         (DL_GPIO_PIN_13)
#define huidu_PIN_7_IOMUX                                        (IOMUX_PINCM30)



/* clang-format on */

void SYSCFG_DL_init(void);
void SYSCFG_DL_initPower(void);
void SYSCFG_DL_GPIO_init(void);
void SYSCFG_DL_SYSCTL_init(void);
void SYSCFG_DL_PWM_MOTOR_init(void);
void SYSCFG_DL_TIMER_TICK_init(void);
void SYSCFG_DL_I2C_0_init(void);
void SYSCFG_DL_Tuoluoyi_init(void);
void SYSCFG_DL_lora_init(void);
void SYSCFG_DL_SPI_OLED_init(void);

void SYSCFG_DL_SYSTICK_init(void);

bool SYSCFG_DL_saveConfiguration(void);
bool SYSCFG_DL_restoreConfiguration(void);

#ifdef __cplusplus
}
#endif

#endif /* ti_msp_dl_config_h */
