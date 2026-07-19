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
bool sr04_filter_add(
    Sr04Filter *filter, float distance_cm, float *output_cm);
bool sr04_filter_get(const Sr04Filter *filter, float *output_cm);
void sr04_filter_invalidate(Sr04Filter *filter);

#endif
