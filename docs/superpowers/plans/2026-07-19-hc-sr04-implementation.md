# HC-SR04 Continuous Ranging Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Add nonblocking HC-SR04 ranging on PB23/PB27 and show the filtered distance in place of the OLED `TG=` field while preserving the existing car behavior.

**Architecture:** SysConfig assigns PB23 to Trig and PB27/TIMG6 to combined-edge capture. A hardware driver handles triggering, capture timeout, and interrupt state; a dependency-free logic module performs pulse conversion and five-sample trimmed-mean filtering so it can be tested with host GCC.

**Tech Stack:** C11, TI MSPM0 DriverLib, TI SysConfig 1.24, TI Arm Clang 4.0.3 LTS, MinGW GCC host tests, CCS generated makefiles.

---

## File Map

- Create `hardware/hw_sr04_logic.h`: pure conversion, validation, and filter API.
- Create `hardware/hw_sr04_logic.c`: dependency-free ranging math and trimmed-mean filter.
- Create `hardware/hw_sr04.h`: embedded driver API and ISR alias.
- Create `hardware/hw_sr04.c`: Trig scheduling, capture ISR, timeout, and foreground processing.
- Create `tests/test_sr04_logic.c`: native unit tests for conversion, range checks, and filtering.
- Modify `empty.syscfg`: allocate PB23, PB27, and TIMG6.
- Modify `app/board.h`: expose the SR04 driver to application code.
- Modify `empty.c`: initialize/process the driver and replace `TG=` with distance text.

### Task 1: Test And Implement Ranging Math

**Files:**
- Create: `tests/test_sr04_logic.c`
- Create: `hardware/hw_sr04_logic.h`
- Create: `hardware/hw_sr04_logic.c`

- [ ] **Step 1: Write the failing host test**

Create `tests/test_sr04_logic.c` with assertions covering 2.5 us timer conversion, the 2-400 cm valid range, raw startup output, and trimmed-mean filtering:

```c
#include <assert.h>
#include <math.h>
#include <stdbool.h>
#include "../hardware/hw_sr04_logic.h"

static bool near(float actual, float expected, float tolerance)
{
    return fabsf(actual - expected) <= tolerance;
}

int main(void)
{
    Sr04Filter filter;
    float value = 0.0f;

    assert(near(sr04_ticks_to_cm(2307U), 100.0f, 0.1f));
    assert(!sr04_distance_is_valid(1.9f));
    assert(sr04_distance_is_valid(2.0f));
    assert(sr04_distance_is_valid(400.0f));
    assert(!sr04_distance_is_valid(400.1f));

    sr04_filter_init(&filter);
    assert(!sr04_filter_get(&filter, &value));
    assert(sr04_filter_add(&filter, 10.0f, &value));
    assert(near(value, 10.0f, 0.001f));
    assert(sr04_filter_add(&filter, 100.0f, &value));
    assert(near(value, 100.0f, 0.001f));
    assert(sr04_filter_add(&filter, 20.0f, &value));
    assert(near(value, 20.0f, 0.001f));
    assert(sr04_filter_add(&filter, 30.0f, &value));
    assert(sr04_filter_add(&filter, 40.0f, &value));
    assert(near(value, 30.0f, 0.001f));

    sr04_filter_invalidate(&filter);
    assert(!sr04_filter_get(&filter, &value));
    return 0;
}
```

- [ ] **Step 2: Run the test and verify it fails**

Run from the project root:

```powershell
C:\mingw\bin\gcc.exe -std=c11 -Wall -Wextra -Werror tests\test_sr04_logic.c hardware\hw_sr04_logic.c -o tests\test_sr04_logic.exe
```

Expected: compilation fails because `hw_sr04_logic.h` and its functions do not exist.

- [ ] **Step 3: Implement the pure logic API**

Create `hardware/hw_sr04_logic.h`:

```c
#ifndef HW_SR04_LOGIC_H
#define HW_SR04_LOGIC_H

#include <stdbool.h>
#include <stdint.h>

#define SR04_SAMPLE_COUNT 5U

typedef struct {
    float samples[SR04_SAMPLE_COUNT];
    uint8_t count;
    uint8_t next;
    float output_cm;
    bool valid;
} Sr04Filter;

float sr04_ticks_to_cm(uint32_t ticks);
bool sr04_distance_is_valid(float distance_cm);
void sr04_filter_init(Sr04Filter *filter);
bool sr04_filter_add(Sr04Filter *filter, float distance_cm, float *output_cm);
bool sr04_filter_get(const Sr04Filter *filter, float *output_cm);
void sr04_filter_invalidate(Sr04Filter *filter);

#endif
```

Create `hardware/hw_sr04_logic.c`. Use `ticks * 0.0433375f`, reject values outside 2.0-400.0 cm, and maintain a five-entry circular buffer. For one or two samples return the newest input. For three or more samples, copy the valid entries, sort ascending, discard the first and last values, and average the remainder. `sr04_filter_invalidate()` clears only `valid`, allowing later good samples to recover immediately.

- [ ] **Step 4: Run the host test and verify it passes**

```powershell
C:\mingw\bin\gcc.exe -std=c11 -Wall -Wextra -Werror tests\test_sr04_logic.c hardware\hw_sr04_logic.c -o tests\test_sr04_logic.exe
.\tests\test_sr04_logic.exe
```

Expected: compiler exit code 0 and test executable exit code 0 with no output.

- [ ] **Step 5: Commit the logic unit**

```powershell
git add hardware/hw_sr04_logic.c hardware/hw_sr04_logic.h tests/test_sr04_logic.c
git commit -m "feat: add tested HC-SR04 ranging math"
```

### Task 2: Allocate SysConfig Hardware Resources

**Files:**
- Modify: `empty.syscfg`

- [ ] **Step 1: Add capture and GPIO instances**

Add a CAPTURE module/instance beside the existing imports and add `GPIO9` after `GPIO8`:

```javascript
const CAPTURE  = scripting.addModule("/ti/driverlib/CAPTURE", {}, false);
const CAPTURE1 = CAPTURE.addInstance();
const GPIO9    = GPIO.addInstance();
```

Configure capture before the GPIO sections:

```javascript
CAPTURE1.$name                      = "SR04_CAPTURE";
CAPTURE1.captMode                   = "COMBINED_UP";
CAPTURE1.timerStartTimer            = true;
CAPTURE1.ccIndex                    = 1;
CAPTURE1.interrupts                 = ["CC0_UP","CC1_UP"];
CAPTURE1.timerPeriod                = "30ms";
CAPTURE1.timerClkPrescale           = 200;
CAPTURE1.peripheral.$assign         = "TIMG6";
CAPTURE1.peripheral.ccp1Pin.$assign = "PB27";
CAPTURE1.ccp1PinConfig.$name        = "ti_driverlib_gpio_GPIOPinSr04Echo";
```

Configure Trig after `GPIO8`:

```javascript
GPIO9.$name                          = "SR04";
GPIO9.port                           = "PORTB";
GPIO9.associatedPins[0].$name        = "TRIG";
GPIO9.associatedPins[0].initialValue = "CLEAR";
GPIO9.associatedPins[0].assignedPin  = "23";
```

- [ ] **Step 2: Generate configuration and check conflicts**

Run from `Debug`:

```powershell
E:\ti\ccs2020\ccs\utils\sysconfig_1.24.0\sysconfig_cli.bat -s C:\ti\mspm0_sdk_2_05_01_00\.metadata\product.json --script ..\empty.syscfg -o . --compiler ticlang
```

Expected: exit code 0 and no resource-conflict diagnostics.

- [ ] **Step 3: Verify generated names and assignments**

```powershell
rg -n "SR04_CAPTURE_INST|SR04_PORT|SR04_TRIG_PIN|TIMG6|DL_GPIO_PIN_23|DL_GPIO_PIN_27" ti_msp_dl_config.h ti_msp_dl_config.c
```

Expected: generated definitions point to TIMG6, PB23, and PB27.

- [ ] **Step 4: Commit source configuration only**

```powershell
git add empty.syscfg
git commit -m "feat: configure HC-SR04 capture pins"
```

Do not commit `Debug` generated artifacts unless they were already tracked and changed by the project.

### Task 3: Implement The Nonblocking Embedded Driver

**Files:**
- Create: `hardware/hw_sr04.h`
- Create: `hardware/hw_sr04.c`

- [ ] **Step 1: Define the public driver contract**

Create `hardware/hw_sr04.h`:

```c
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
```

- [ ] **Step 2: Implement capture state and scheduling**

Create `hardware/hw_sr04.c` with these constants and state:

```c
#include "hw_sr04.h"
#include "hw_sr04_logic.h"

#define SR04_TRIGGER_INTERVAL_TICKS 10U
#define SR04_ECHO_TIMEOUT_TICKS 2U

static volatile uint32_t rising_capture;
static volatile uint32_t falling_capture;
static volatile bool capture_ready;
static volatile bool rising_seen;
static uint32_t trigger_tick;
static bool waiting_for_echo;
static Sr04Filter distance_filter;
```

`sr04_init()` must clear Trig, initialize the filter/state, clear and enable `SR04_CAPTURE_INST_INT_IRQN`, and start TIMG6. `sr04_process()` must:

1. Atomically snapshot and clear `capture_ready` with the capture IRQ briefly disabled.
2. Compute wrapped ticks as `falling >= rising ? falling - rising : (SR04_CAPTURE_INST_LOAD_VALUE + 1U - rising) + falling`.
3. Convert and validate the distance, adding valid samples to `distance_filter`.
4. Invalidate the filter and reset capture flags if an outstanding measurement exceeds two 20 ms ticks.
5. When idle and ten ticks have elapsed, set Trig, call `delay_us(15)`, clear Trig, record `trigger_tick`, and set `waiting_for_echo`.

The ISR must switch on `DL_TimerG_getPendingInterrupt(SR04_CAPTURE_INST)`. On `DL_TIMERG_IIDX_CC0_UP`, capture CC0 and set `rising_seen`. On `DL_TIMERG_IIDX_CC1_UP`, accept CC1 only if `rising_seen`, then set `capture_ready`. It must not perform floating-point work or OLED calls.

- [ ] **Step 3: Compile the new driver objects with TI Arm Clang**

After SysConfig generation, use the same include and device options as the project to compile both new sources, or refresh the CCS Debug build metadata so the hardware wildcard includes them. Expected: no errors, no warnings, and exactly one `TIMG6_IRQHandler` definition.

- [ ] **Step 4: Re-run host logic tests**

```powershell
C:\mingw\bin\gcc.exe -std=c11 -Wall -Wextra -Werror tests\test_sr04_logic.c hardware\hw_sr04_logic.c -o tests\test_sr04_logic.exe
.\tests\test_sr04_logic.exe
```

Expected: exit code 0.

- [ ] **Step 5: Commit the driver**

```powershell
git add hardware/hw_sr04.c hardware/hw_sr04.h
git commit -m "feat: add nonblocking HC-SR04 driver"
```

### Task 4: Integrate Main Loop And OLED Output

**Files:**
- Modify: `app/board.h`
- Modify: `empty.c`

- [ ] **Step 1: Expose and initialize the driver**

Add `#include "hw_sr04.h"` beside the other hardware headers in `app/board.h`. In `main()`, call `sr04_init()` after `SYSCFG_DL_init()` and before entering the main loop.

- [ ] **Step 2: Process ranging continuously**

At the start of the main loop, call:

```c
sr04_process(tracing_update_count);
```

Use the interrupt-maintained 20 ms count rather than `system_time`, whose current value advances once per main-loop iteration.

- [ ] **Step 3: Replace the first OLED field**

Before formatting the first line, read the driver:

```c
float distance_cm = 0.0f;
bool distance_valid = sr04_get_distance_cm(&distance_cm);
```

Format one of these two strings while preserving the existing `AG=` value:

```c
if (distance_valid) {
    sprintf(buff, "D=%5.1fcm AG=%c%d.%d ", distance_cm,
            angle_sign, angle_abs_x10 / 10, angle_abs_x10 % 10);
} else {
    sprintf(buff, "D=---.-cm AG=%c%d.%d ",
            angle_sign, angle_abs_x10 / 10, angle_abs_x10 % 10);
}
```

Keep OLED rows 16, 32, and 48 unchanged.

- [ ] **Step 4: Build the complete Debug firmware**

Refresh the CCS Debug build metadata so the new hardware sources appear in `Debug/hardware/subdir_vars.mk`, then run:

```powershell
E:\ti\ccs2020\ccs\utils\bin\gmake.exe -C Debug -j4 all
```

Expected: SysConfig succeeds, all new sources compile, link succeeds, and `Debug/auto_car.out` is produced without duplicate ISR or unresolved symbol errors.

- [ ] **Step 5: Review the diff for user-change preservation**

```powershell
git diff -- app/board.h empty.c empty.syscfg hardware/hw_sr04.c hardware/hw_sr04.h hardware/hw_sr04_logic.c hardware/hw_sr04_logic.h tests/test_sr04_logic.c
git status --short
```

Expected: the SR04 changes are present and unrelated existing edits in `app/app_position_pid.c`, `app/app_question_task.c`, `app/app_question_task.h`, and `empty.c` remain intact.

- [ ] **Step 6: Commit integration files only**

```powershell
git add app/board.h empty.c
git commit -m "feat: display ultrasonic distance on OLED"
```

### Task 5: Hardware Acceptance Check

**Files:**
- No source changes expected.

- [ ] **Step 1: Verify electrical connection before powering**

Confirm HC-SR04 Trig is connected to PB23, Echo reaches PB27 through a 5 V-to-3.3 V divider or level shifter, and grounds are common.

- [ ] **Step 2: Flash and check continuous display**

Flash `Debug/auto_car.out`. Expected: first OLED line shows `D=xxx.xcm AG=...`, updates about five times per second, and the remaining three lines continue updating.

- [ ] **Step 3: Check known distances and timeout**

Test at approximately 10 cm, 50 cm, and 100 cm. Expected: stable readings near each reference. Disconnect or block Echo. Expected: within about 40 ms after a missing echo, the display changes to `D=---.-cm` and the car loop remains responsive.

- [ ] **Step 4: Run final automated verification**

```powershell
C:\mingw\bin\gcc.exe -std=c11 -Wall -Wextra -Werror tests\test_sr04_logic.c hardware\hw_sr04_logic.c -o tests\test_sr04_logic.exe
.\tests\test_sr04_logic.exe
E:\ti\ccs2020\ccs\utils\bin\gmake.exe -C Debug -j4 all
git status --short
```

Expected: host tests and firmware build exit 0. Only the user's pre-existing unrelated working-tree modifications may remain uncommitted.
