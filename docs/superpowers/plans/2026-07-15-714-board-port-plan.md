# 714 Extension Board Port Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Port `software/auto_car` to the 714 extension board while preserving its application/task APIs and the new JY901S software-I2C driver.

**Architecture:** Replace the broad SysConfig with a conflict-free configuration containing only the hardware used by the four tasks. Keep `app/` and `middle/` unchanged; adapt `hw_motor`, `hw_encoder`, `hw_key`, `hw_oled`, and `hw_remind` behind their existing public APIs.

**Tech Stack:** MSPM0G3507 DriverLib, TI SysConfig, ARM Clang, PowerShell static verification.

---

### Task 1: Add Failing Port Assertions

**Files:**
- Create: `software/auto_car/tools/verify_714_port.ps1`

- [ ] Create a verifier that reads `empty.syscfg` and hardware sources and asserts the final motor, encoder, gyro, key, tracking, OLED, LED, reminder, timer, and J-Link mappings.
- [ ] Run `powershell -ExecutionPolicy Bypass -File tools/verify_714_port.ps1` from `software/auto_car`.
- [ ] Confirm it fails because the current project still uses four-PWM motors, PA28/PA31 gyro pins, the old encoder mapping, five keys, and I2C OLED transport.

### Task 2: Replace SysConfig With the 714 Hardware Set

**Files:**
- Modify: `software/auto_car/empty.syscfg`

- [ ] Keep SYSCTL, Board, and SWD on PA19/PA20.
- [ ] Configure TB6612 GPIO outputs AIN1/AIN2/BIN1/BIN2 on PA14/PA15/PA12/PA13, initially high.
- [ ] Configure TIMA1 PWM C0/C1 on PB0/PA16 with a 5000-count period and inverted channels.
- [ ] Configure encoder A/B inputs as PA27/PA26 and PA31/PA28, with rising-edge interrupts only on A phases.
- [ ] Configure JY901S software-I2C GPIO SDA/SCL on PB16/PB15.
- [ ] Configure four active-low pull-up task keys on PB25/PB24/PA24/PA25.
- [ ] Keep tracking SDA/SCL on PA0/PA1.
- [ ] Configure SPI1 OLED SCLK/MOSI/MISO on PB9/PB8/PB7 and RES/DC/CS GPIO on PB10/PB11/PB14.
- [ ] Configure LED/reminder outputs on PB22/PB17.
- [ ] Configure TIMA0 periodic ZERO interrupt at 20 ms and retain SysTick.
- [ ] Remove ADC, UART2, spare PWM, servo, BLE, ranging, and other unused instances.
- [ ] Run the verifier and confirm SysConfig mapping assertions pass while driver assertions still fail.

### Task 3: Adapt TB6612 Motor Output

**Files:**
- Modify: `software/auto_car/hardware/hw_motor.c`
- Modify: `software/auto_car/hardware/hw_motor.h`

- [ ] Add direction helpers for AIN1/AIN2 and BIN1/BIN2 using generated TB6612 GPIO macros.
- [ ] Preserve `set_all_motor(int left_speed, int right_speed)` and clamp both inputs to `-5000..5000`.
- [ ] Map left motor magnitude to TIMA1 C1/PA16 and right motor magnitude to TIMA1 C0/PB0.
- [ ] Use sign to select forward/reverse direction and use both direction inputs high for zero/brake.
- [ ] Run the verifier and confirm motor assertions pass.

### Task 4: Adapt Encoders And Four Keys

**Files:**
- Modify: `software/auto_car/hardware/hw_encoder.c`
- Modify: `software/auto_car/hardware/hw_key.c`
- Modify: `software/auto_car/middle/mid_button.c`

- [ ] Keep x1 quadrature behavior, but read left B from PA26 and right B from PA28 through generated macros.
- [ ] Clear only the PA27 and PA31 A-phase interrupt flags.
- [ ] Map task 1/2/3/4 to up/left/right/down reads on PB25/PB24/PA24/PA25.
- [ ] Remove center-key registration and scan callbacks so no fifth pin is required.
- [ ] Run the verifier and confirm encoder/key assertions pass.

### Task 5: Adapt OLED And Reminder Transport

**Files:**
- Modify: `software/auto_car/hardware/hw_oled.c`
- Modify: `software/auto_car/hardware/hw_oled.h`
- Modify: `software/auto_car/hardware/hw_remind.c`

- [ ] Preserve the OLED framebuffer and drawing APIs.
- [ ] Replace software-I2C byte transmission with SPI1 `DL_SPI_transmitData8`, busy wait, and RES/DC/CS controls.
- [ ] Restore the reset delay and SPI OLED initialization sequence used by the 714 board.
- [ ] Replace PWM buzzer calls with PB17 digital reminder output while retaining `beep_on()` and `beep_off()`.
- [ ] Run the verifier and confirm all static port assertions pass.

### Task 6: Generate And Build

**Files:**
- Generated: `software/auto_car/Debug/ti_msp_dl_config.c`
- Generated: `software/auto_car/Debug/ti_msp_dl_config.h`

- [ ] Run the configured SysConfig CLI through the CCS generated makefile.
- [ ] Clean and rebuild `auto_car.out` with TI ARM Clang.
- [ ] Confirm zero compile/link errors and confirm the map contains `TIMA0_IRQHandler`, `GROUP1_IRQHandler`, OLED SPI symbols, and motor functions.
- [ ] Re-run `tools/verify_714_port.ps1` after generation.
- [ ] Document that physical verification must proceed with wheels lifted: keys, OLED, JY901S angle, signed encoder counts, low-duty left/right motor direction, tracking, then tasks 1-4.

