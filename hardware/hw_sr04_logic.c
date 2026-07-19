#include "hw_sr04_logic.h"

#define SR04_CM_PER_TICK 0.0433375f
#define SR04_MIN_DISTANCE_CM 2.0f
#define SR04_MAX_DISTANCE_CM 400.0f

float sr04_ticks_to_cm(uint32_t ticks)
{
    return (float) ticks * SR04_CM_PER_TICK;
}

bool sr04_distance_is_valid(float distance_cm)
{
    return distance_cm >= SR04_MIN_DISTANCE_CM &&
           distance_cm <= SR04_MAX_DISTANCE_CM;
}

void sr04_filter_init(Sr04Filter *filter)
{
    uint8_t index;

    for (index = 0U; index < SR04_SAMPLE_COUNT; index++) {
        filter->samples[index] = 0.0f;
    }
    filter->count = 0U;
    filter->next = 0U;
    filter->output_cm = 0.0f;
    filter->valid = false;
}

static float sr04_trimmed_mean(const Sr04Filter *filter)
{
    float sorted[SR04_SAMPLE_COUNT];
    float sum = 0.0f;
    uint8_t index;
    uint8_t inner;

    for (index = 0U; index < filter->count; index++) {
        sorted[index] = filter->samples[index];
    }

    for (index = 0U;
         index < (uint8_t) (filter->count - 1U); index++) {
        for (inner = 0U;
             inner < (uint8_t) (filter->count - index - 1U); inner++) {
            if (sorted[inner] > sorted[inner + 1U]) {
                float swap = sorted[inner];
                sorted[inner] = sorted[inner + 1U];
                sorted[inner + 1U] = swap;
            }
        }
    }

    for (index = 1U; index + 1U < filter->count; index++) {
        sum += sorted[index];
    }

    return sum / (float) (filter->count - 2U);
}

bool sr04_filter_add(
    Sr04Filter *filter, float distance_cm, float *output_cm)
{
    if (!sr04_distance_is_valid(distance_cm)) {
        return false;
    }

    filter->samples[filter->next] = distance_cm;
    filter->next = (uint8_t) ((filter->next + 1U) % SR04_SAMPLE_COUNT);
    if (filter->count < SR04_SAMPLE_COUNT) {
        filter->count++;
    }

    if (filter->count < 3U) {
        filter->output_cm = distance_cm;
    } else {
        filter->output_cm = sr04_trimmed_mean(filter);
    }
    filter->valid = true;

    if (output_cm != 0) {
        *output_cm = filter->output_cm;
    }
    return true;
}

bool sr04_filter_get(const Sr04Filter *filter, float *output_cm)
{
    if (!filter->valid) {
        return false;
    }
    if (output_cm != 0) {
        *output_cm = filter->output_cm;
    }
    return true;
}

void sr04_filter_invalidate(Sr04Filter *filter)
{
    filter->valid = false;
}

uint32_t sr04_capture_delta_ticks(
    uint32_t rising, uint32_t falling, uint32_t period_ticks)
{
    if (falling >= rising) {
        return falling - rising;
    }

    return (period_ticks - rising) + falling;
}

void sr04_capture_state_init(volatile Sr04CaptureState *state)
{
    state->rising = 0U;
    state->falling = 0U;
    state->armed = false;
    state->rising_seen = false;
    state->ready = false;
}

void sr04_capture_arm(volatile Sr04CaptureState *state)
{
    state->rising_seen = false;
    state->ready = false;
    state->armed = true;
}

void sr04_capture_disarm(volatile Sr04CaptureState *state)
{
    state->armed = false;
    state->rising_seen = false;
    state->ready = false;
}

void sr04_capture_on_rise(
    volatile Sr04CaptureState *state, uint32_t capture)
{
    if (!state->armed) {
        return;
    }

    state->rising = capture;
    state->rising_seen = true;
}

void sr04_capture_on_fall(
    volatile Sr04CaptureState *state, uint32_t capture)
{
    if (!state->armed || !state->rising_seen) {
        return;
    }

    state->falling = capture;
    state->rising_seen = false;
    state->armed = false;
    state->ready = true;
}

bool sr04_capture_take(volatile Sr04CaptureState *state,
    uint32_t *rising, uint32_t *falling)
{
    if (!state->ready) {
        return false;
    }

    *rising = state->rising;
    *falling = state->falling;
    state->ready = false;
    return true;
}
