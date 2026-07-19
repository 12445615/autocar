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

typedef struct {
    uint32_t rising;
    uint32_t falling;
    bool armed;
    bool rising_seen;
    bool ready;
} Sr04CaptureState;

float sr04_ticks_to_cm(uint32_t ticks);
bool sr04_distance_is_valid(float distance_cm);
void sr04_filter_init(Sr04Filter *filter);
bool sr04_filter_add(
    Sr04Filter *filter, float distance_cm, float *output_cm);
bool sr04_filter_get(const Sr04Filter *filter, float *output_cm);
void sr04_filter_invalidate(Sr04Filter *filter);

uint32_t sr04_capture_delta_ticks(
    uint32_t rising, uint32_t falling, uint32_t period_ticks);
void sr04_capture_state_init(volatile Sr04CaptureState *state);
void sr04_capture_arm(volatile Sr04CaptureState *state);
void sr04_capture_disarm(volatile Sr04CaptureState *state);
void sr04_capture_on_rise(
    volatile Sr04CaptureState *state, uint32_t capture);
void sr04_capture_on_fall(
    volatile Sr04CaptureState *state, uint32_t capture);
bool sr04_capture_take(volatile Sr04CaptureState *state,
    uint32_t *rising, uint32_t *falling);

#endif
