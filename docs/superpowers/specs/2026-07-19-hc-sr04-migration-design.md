# HC-SR04 Nonblocking Migration Design

Date: 2026-07-19

## Goal

Migrate continuous HC-SR04 ultrasonic ranging from the legacy MSPM0 project into `auto_car`. Show the latest distance on the first OLED line in place of the existing `TG=` field. This change does not add braking or obstacle-avoidance behavior.

## Hardware Resources

- Trig: PB23, configured as a GPIO output and normally low.
- Echo: PB27, connected to TIMG6 capture input.
- Capture mode: combined rising/falling edge capture, using CC0 for the rising edge and CC1 for the falling edge.
- Capture period: 30 ms, with the legacy prescaler retained so each counter tick is 2.5 us.
- Existing TIMA0 system tick and TIMA1 motor PWM remain unchanged.

The HC-SR04 Echo output can be 5 V. PB27 must be protected with a voltage divider or logic-level shifter suitable for a 3.3 V MCU input.

## Software Structure

Add `hardware/hw_sr04.c` and `hardware/hw_sr04.h`, following the current hardware-layer naming convention. Add the header to `app/board.h` and initialize the module after `SYSCFG_DL_init()`.

The driver owns capture state, sample history, validity, and timeout handling. Application code accesses distance through a small API rather than reading driver globals directly:

- `sr04_init()` initializes capture interrupt state and starts TIMG6.
- `sr04_process(tick)` sends a measurement trigger when due and processes completed samples without a long delay.
- `sr04_get_distance_cm(float *distance_cm)` returns whether a valid filtered value is available.

## Measurement Flow

The main loop calls `sr04_process()` using the existing 20 ms timer update count as its time base. Every 10 ticks, approximately 200 ms, the driver raises Trig for 15 us and immediately returns after lowering it. The legacy 200 ms blocking delay is removed.

The TIMG6 interrupt records the rising and falling capture values. When both edges are available, foreground processing converts pulse width to centimeters using the existing 25 C sound-speed constant. Measurements outside the HC-SR04 operating range or missing a falling edge before timeout are rejected.

The driver keeps five valid samples. With three or more samples, it sorts a local copy, removes the minimum and maximum, and averages the remainder. Until then, it reports the latest valid raw sample.

## OLED Output

The first line changes from:

`TG=+12.3 AG=+10.2`

to:

`D=123.4cm AG=+10.2`

The existing `AG=` value remains. Before the first valid reading, or after a measurement timeout with no valid sample, the distance field displays `D=---.-cm`. The other OLED lines remain unchanged.

## Concurrency And Failure Handling

Capture values and ready flags shared with the interrupt are `volatile`. The interrupt only captures timestamps and flags completion; floating-point conversion, filtering, and display formatting stay in the main loop.

Counter wraparound is handled with unsigned arithmetic. A timed-out measurement resets the pending edge state so a late Echo pulse cannot be paired with a later trigger. Invalid samples do not enter the filter.

## Verification

- Regenerate or build SysConfig output and confirm PB23, PB27, and TIMG6 have no resource conflicts.
- Compile the CCS Debug configuration without new warnings or duplicate interrupt handlers.
- Confirm Trig pulses recur at about 200 ms without delaying key, state-machine, motor, encoder, or tracing processing.
- Test known distances across the intended range and confirm filtered readings remain stable.
- Disconnect or block Echo and confirm the display changes to the invalid marker without locking the main loop.
- Confirm `AG=` and the remaining OLED lines continue updating.

## Out Of Scope

- Automatic stopping, speed control, or obstacle avoidance based on distance.
- Changing the current motor, encoder, tracing, key, gyro, or task-state behavior.
- Changing the HC-SR04 wiring from the legacy PB23/PB27 assignment.
